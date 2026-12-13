-- AbyssDoorGuard: the Abyss tear-down barricades (the boarded doors in the dungeon) ignore slash and stab hits.
-- Blunt hits (maces, hammers, flails, pommels, hafts, the flat of a blade, fists, bodies, thrown things) are left
-- exactly as the game does them.
--
-- A standalone UE4SS Lua mod. It only reads the game's own hit data and only writes the barricade planks' health
-- and, briefly, their constraint break limit.
--
-- How a barricade plank is damaged (game Blueprint BP_TearDown_Barricade_Door / _Simple):
--   * its OnComponentHit subtracts the hit impulse (x0.1 for things that are not weapons), never below 0.1;
--   * its Tick subtracts the plank constraint's pull force x delta time, and snaps the plank at 0.
-- How the game tells a cut from a blunt hit: the hitting weapon's "Collision Hit" works out, for the contact, its
-- Edge Alignment, Tip Alignment, Stab?, the closest tip's sharpness and whether that tip is Piercing. A blade bites
-- in only when the tip is Piercing and its cutting rate (EdgeAlign*EdgeSharp + TipAlign*TipSharp) is at least 10.
-- This mod uses exactly that rule: such a hit is a stab (Stab? true) or a slash; anything else is blunt.
--
-- UE4SS only runs Blueprint hooks after the function, so the mod lets the barricade subtract and then puts the
-- health back. A sharp hit also pushes the plank, and the Blueprint tick turns that push into damage, so for a short
-- while after a slash/stab (and while that blade stays stuck in the plank) the plank is "shielded": the mod keeps the
-- real health itself, the Blueprint sees a large buffer it cannot drain to zero, and the engine break limit of that
-- plank's constraint is raised. Blunt hits during the shield still count, exactly as the game would count them.

local Config = {
    Debug = false,          -- true: one line per barricade hit in UE4SS.log (door, plank, kind, damage game -> mod)
    BiteCuttingRate = 10.0, -- the game's own minimum cutting rate for a Piercing tip to bite (keep as is)
    ShieldSeconds = 0.5,    -- how long after a slash/stab the plank's tick drain is refunded
}

-- A file named debug.txt next to this script's folder (Mods\AbyssDoorGuard\debug.txt) also turns Debug on.
do
    local src = debug.getinfo(1, "S").source:gsub("^@", "")
    local dir = src:match("^(.*[/\\])Scripts[/\\]") or ""
    local f = io.open(dir .. "debug.txt", "r")
    if f then f:close(); Config.Debug = true end
end

local TAG = "[AbyssDoorGuard] "
local BUFFER = 1.0e9          -- what the Blueprint sees while a plank is shielded (real health + BUFFER)
local HIGH_BREAK = 1.0e12     -- constraint break limit while shielded
local GAME_BREAK = 8.0e6      -- the barricade constraints' own limit (used if reading it fails)
local FLOOR = 0.1             -- the Blueprint never lets a hit take a plank below this

local function log(msg) print(TAG .. msg .. "\n") end
local function dbg(msg) if Config.Debug then log(msg) end end

local BARRICADES = {
    "/Game/Blueprints/Procedural/Structures/BP_TearDown_Barricade_Door.BP_TearDown_Barricade_Door_C",
    "/Game/Blueprints/Procedural/Structures/BP_TearDown_Barricade_Simple.BP_TearDown_Barricade_Simple_C",
}
local WEAPON_CLASS = "/Game/Assets/Weapons/Blueprints/ModularWeaponBP.ModularWeaponBP_C"
local WEAPON_HIT = WEAPON_CLASS .. ":Collision Hit"
local function plank_hit_fn(n)
    return ("BndEvt__BP_TearDown_Barricade_Door_Plank %d_K2Node_ComponentBoundEvent_%d_ComponentHitSignature__DelegateSignature"):format(n, n)
end

-- ---------------------------------------------------------------- small helpers

local function valid(o)
    if o == nil then return false end
    local ok, v = pcall(function() return o:IsValid() end)
    return ok and v == true
end
local function addr(o)
    local ok, v = pcall(function() return o:GetAddress() end)
    if ok then return v end
end
local function get(param)
    if param == nil then return nil end
    local ok, v = pcall(function() return param:get() end)
    if ok then return v end
end
local function num(v) if type(v) == "number" then return v end return 0.0 end
local function vlen(v)
    if v == nil then return 0.0 end
    local x, y, z = num(v.X), num(v.Y), num(v.Z)
    return math.sqrt(x * x + y * y + z * z)
end
local function short_name(o)
    local ok, n = pcall(function() return o:GetFName():ToString() end)
    return ok and n or "?"
end

local classes = { barricade = {}, weapon = nil }
local function find_classes()
    for i, path in ipairs(BARRICADES) do
        if not valid(classes.barricade[i]) then
            local c = StaticFindObject(path)
            if valid(c) then classes.barricade[i] = c end
        end
    end
    if not valid(classes.weapon) then
        local c = StaticFindObject(WEAPON_CLASS)
        if valid(c) then classes.weapon = c end
    end
end
local function is_barricade(o)
    for _, c in pairs(classes.barricade) do
        if valid(c) then
            local ok, r = pcall(function() return o:IsA(c) end)
            if ok and r then return true end
        end
    end
    return false
end
local function is_weapon(o)
    if not valid(classes.weapon) then return false end
    local ok, r = pcall(function() return o:IsA(classes.weapon) end)
    return ok and r == true
end

-- ---------------------------------------------------------------- per-barricade state

local doors = {}   -- [barricade address] = { obj, clock, planks = { [n] = plank state } }
local epoch = 0    -- bumps on every barricade tick: hits of one physics dispatch share an epoch
local weapon_hits = {}  -- [weapon address] = { epoch, door, n, impulse, kind, cr, clock }

local function health_key(n) return ("Plank %d Health"):format(n) end

local function door_state(obj)
    local a = addr(obj)
    if not a then return nil end
    local d = doors[a]
    if d == nil or not valid(d.obj) then
        d = { obj = obj, clock = 0.0, name = short_name(obj), planks = {} }
        for n = 1, 3 do
            d.planks[n] = { last = nil, shielded = false, real = nil, untilt = 0.0, blades = {}, pending = {}, drained = 0.0 }
        end
        doors[a] = d
    end
    return d
end

local function plank_comp(d, n)
    local ok, c = pcall(function() return d.obj["Plank " .. n] end)
    if ok then return c end
end
local function constraint(d, n)
    local ok, c = pcall(function() return d.obj["PhysicsConstraint" .. n] end)
    if ok and valid(c) then return c end
end
local function read_health(d, n)
    local ok, v = pcall(function() return d.obj[health_key(n)] end)
    if ok and type(v) == "number" then return v end
end
local function write_health(d, n, v)
    pcall(function() d.obj[health_key(n)] = v end)
    d.planks[n].last = v
end

local function set_break(d, n, high)
    local c = constraint(d, n)
    if not c then return end
    local broken = false
    pcall(function() broken = c:IsBroken() end)
    if broken then return end
    local p = d.planks[n]
    if high then
        if p.game_break == nil then
            local ok, v = pcall(function() return c.ConstraintInstance.ProfileInstance.LinearBreakThreshold end)
            p.game_break = (ok and type(v) == "number" and v > 0) and v or GAME_BREAK
        end
        pcall(function() c:SetLinearBreakable(true, HIGH_BREAK) end)
    else
        pcall(function() c:SetLinearBreakable(true, p.game_break or GAME_BREAK) end)
    end
end

local function shield(d, n)
    local p = d.planks[n]
    p.untilt = d.clock + Config.ShieldSeconds
    if not p.shielded then
        p.shielded = true
        p.drained = 0.0
        set_break(d, n, true)
    end
    write_health(d, n, p.real + BUFFER)
end

local function unshield(d, n)
    local p = d.planks[n]
    p.shielded = false
    write_health(d, n, p.real)
    set_break(d, n, false)
    if p.drained > 0 then dbg(("%s plank %d shield off: refunded %.1f of push drain; health %.1f"):format(d.name, n, p.drained, p.real)) end
    p.real = nil
end

-- One hit on plank n, its kind now known. delta = what the Blueprint just subtracted.
local function resolve(d, n, kind, delta, cr, weapon)
    local p = d.planks[n]
    local cur = read_health(d, n) or 0.0
    if kind == "blunt" then
        if p.shielded then
            p.real = math.max(p.real - delta, FLOOR)   -- the same as the game would have done
            write_health(d, n, p.real + BUFFER)
            dbg(("%s plank %d blunt: game -%.1f -> mod -%.1f (health %.1f)"):format(d.name, n, delta, delta, p.real))
        else
            dbg(("%s plank %d blunt: game -%.1f -> mod -%.1f (health %.1f)"):format(d.name, n, delta, delta, cur))
        end
        return
    end
    if not p.shielded then p.real = cur + delta end   -- the health before this hit
    if weapon then p.blades[addr(weapon) or 0] = weapon end
    shield(d, n)
    dbg(("%s plank %d %s (cutting rate %.0f): game -%.1f -> mod -0.0 (health %.1f)"):format(d.name, n, kind, cr or 0, delta, p.real))
end

-- The game's own cut/stab test, read from the weapon right after its Collision Hit ran.
local function classify(w)
    local function r(k) local ok, v = pcall(function() return w[k] end); if ok then return v end end
    local ea, ta = num(r("Edge Alignment")), num(r("Tip Alignment"))
    local es, ts = num(r("Edge Sharpness")), num(r("Tip Sharpness"))
    local cr = ea * es + ta * ts
    if r("Piercing") == true and cr >= Config.BiteCuttingRate then
        return (r("Stab?") == true) and "stab" or "slash", cr
    end
    return "blunt", cr
end

local function which_plank(d, comp)
    local a = addr(comp)
    if not a then return nil end
    for n = 1, 3 do
        local c = plank_comp(d, n)
        if c and addr(c) == a then return n end
    end
end

-- ---------------------------------------------------------------- hooks

local function on_plank_hit(n, ctx, hit_comp, other_actor, other_comp, normal_impulse)
    local door = get(ctx)
    if not valid(door) then return end
    local d = door_state(door)
    if not d then return end
    local p = d.planks[n]
    local cur = read_health(d, n)
    if cur == nil then return end
    local other = get(other_actor)
    local imp = vlen(get(normal_impulse))
    local prev = p.last
    if prev == nil then   -- first sight: undo the Blueprint's own formula
        local weaponish = false
        pcall(function() weaponish = other:ActorHasTag(FName("Weapon")) end)
        prev = cur + imp * (weaponish and 1.0 or 0.1)
    end
    local delta = prev - cur
    p.last = cur
    if delta <= 0 then return end            -- not initialized yet, or nothing taken
    if not valid(other) or not is_weapon(other) then
        resolve(d, n, "blunt", delta)
        return
    end
    local wa = addr(other)
    local rec = wa and weapon_hits[wa .. ":" .. n]
    if rec and rec.epoch == epoch and rec.door == d and rec.n == n then
        resolve(d, n, rec.kind, delta, rec.cr, other)
    else
        table.insert(p.pending, { weapon = other, wa = wa, delta = delta, epoch = epoch })
    end
end

local function on_weapon_hit(ctx, hit_comp, other_actor, normal_impulse)
    local other = get(other_actor)
    if not valid(other) or not is_barricade(other) then return end
    local w = get(ctx)
    if not valid(w) then return end
    local d = door_state(other)
    if not d then return end
    -- Did the weapon's own hit code just work this contact out? It then holds this contact's impulse and, in
    -- "Hit Comp", the plank it hit. If its re-hit gate held, its values are from an earlier contact: ignore them.
    local imp = vlen(get(normal_impulse))
    local mine = 0.0
    pcall(function() mine = vlen(w["Normal Impulse"]) end)
    if imp <= 0 or math.abs(mine - imp) > 0.005 * imp + 0.01 then return end
    local hc
    pcall(function() hc = w["Hit Comp"] end)
    local n = hc and which_plank(d, hc)
    local wa = addr(w)
    if not n or not wa then return end
    local kind, cr = classify(w)
    local pend = d.planks[n].pending
    for i = #pend, 1, -1 do
        local e = pend[i]
        if e.wa == wa and e.epoch == epoch then
            table.remove(pend, i)
            resolve(d, n, kind, e.delta, cr, w)
            return
        end
    end
    weapon_hits[wa .. ":" .. n] = { epoch = epoch, door = d, n = n, kind = kind, cr = cr, clock = d.clock }
end

local function on_tick(ctx, delta_seconds)
    local door = get(ctx)
    if not valid(door) then return end
    local d = door_state(door)
    if not d then return end
    epoch = epoch + 1
    d.clock = d.clock + num(get(delta_seconds))
    for n = 1, 3 do
        local p = d.planks[n]
        -- Hits whose weapon never said how it hit (its re-hit gate held): use what that weapon last said about
        -- this plank, if recent, else leave them as the game did them.
        if #p.pending > 0 then
            -- This tick's push drain has already been taken; undo it while the hits are sorted out, then give it
            -- back to the game unless a slash/stab shielded the plank.
            local after_tick = read_health(d, n)
            if after_tick ~= nil and p.last ~= nil and p.last > after_tick then write_health(d, n, p.last) end
            for _, e in ipairs(p.pending) do
                local rec = e.wa and weapon_hits[e.wa .. ":" .. n]
                local kind, cr = "blunt", 0
                if rec and rec.door == d and rec.n == n and d.clock - rec.clock < 1.0 then kind, cr = rec.kind, rec.cr end
                resolve(d, n, kind, e.delta, cr, e.weapon)
            end
            p.pending = {}
            if not p.shielded and after_tick ~= nil then write_health(d, n, after_tick) end
        end
        local cur = read_health(d, n)
        if cur ~= nil then
            if p.shielded then
                if p.last and p.last > cur then p.drained = p.drained + (p.last - cur) end
                local stuck = false
                for k, w in pairs(p.blades) do
                    if not valid(w) then
                        p.blades[k] = nil
                    else
                        local ok, still = pcall(function()
                            return w["Stuck Constraints Array"]:GetArrayNum() > 0 and which_plank(d, w["Hit Comp"]) == n
                        end)
                        if ok and still then stuck = true else p.blades[k] = nil end
                    end
                end
                if stuck then p.untilt = d.clock + Config.ShieldSeconds end
                if d.clock >= p.untilt then unshield(d, n) else write_health(d, n, p.real + BUFFER) end
            else
                p.last = cur
            end
        end
    end
end

-- ---------------------------------------------------------------- registration (classes load with the dungeon)

local registered = {}   -- [function path] = address of the UFunction we hooked
local function hook(path, fn)
    local f = StaticFindObject(path)
    if not valid(f) then return end
    local a = addr(f)
    if registered[path] == a then return end
    local ok, err = pcall(RegisterHook, path, function(...)
        local ok2, e2 = pcall(fn, ...)
        if not ok2 then log("hook error: " .. tostring(e2)) end
    end)
    if ok then
        registered[path] = a
        dbg("hooked " .. path)
    else
        log("could not hook " .. path .. ": " .. tostring(err))
    end
end

local function try_register()
    find_classes()
    hook(WEAPON_HIT, function(ctx, hit_comp, other_actor, ni) on_weapon_hit(ctx, hit_comp, other_actor, ni) end)
    for _, cls in ipairs(BARRICADES) do
        for n = 1, 3 do
            hook(cls .. ":" .. plank_hit_fn(n), function(ctx, a, b, c, d) on_plank_hit(n, ctx, a, b, c, d) end)
        end
        hook(cls .. ":ReceiveTick", on_tick)
    end
    -- forget barricades that are gone
    for a, d in pairs(doors) do
        if not valid(d.obj) then doors[a] = nil end
    end
    for a, r in pairs(weapon_hits) do
        if not valid(r.door.obj) then weapon_hits[a] = nil end
    end
end

local function register_safely()
    local ok, err = pcall(try_register)
    if not ok then log("register error: " .. tostring(err)) end
end
if type(LoopInGameThreadWithDelay) == "function" then
    LoopInGameThreadWithDelay(2000, register_safely)
else
    LoopAsync(2000, function() ExecuteInGameThread(register_safely); return false end)
end

log("loaded (slash and stab no longer damage Abyss barricades; debug " .. (Config.Debug and "on" or "off") .. ")")

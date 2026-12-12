# Writes steps-*.txt for the slot-anchor-freed cases (run: py gen.py).
knife="/Game/Assets/Weapons/Blueprints/Built_Weapons/Reforged/BP_Weapon_Reforged_Baurnwehr_B_1.BP_Weapon_Reforged_Baurnwehr_B_1_C"
pav="/Game/Assets/Weapons/Blueprints/Built_Weapons/Shield_Pavise_Light.Shield_Pavise_Light_C"
cellar="/Game/Maps/Arenas/Map_Arena_Cellar"; yard="/Game/Maps/Arenas/Map_Arena_Yard"; menu="/Game/Maps/Menus/Map_Menu_Startup"
def hang(t,L,wait=True,checks=True):
    if wait: L.append(f"{t:.1f}:hsvr.wait room_ready = 1 20 0 room revealed")
    L += [f"{t+0.3:.1f}:hsvr.player_immortal", f"{t+0.35:.2f}:hsvr.fake_head_drop 0", f"{t+0.4:.1f}:hsvr.arm_move 1",
          # knife: into the right hand, hand to belt slot R 1, let go there (the B&S holster; its slot joint goes on a belt anchor)
          f"{t+0.5:.1f}:hsvr.squeeze 1 1", f"{t+0.7:.1f}:hsvr.give_weapon {knife}", f"{t+1.5:.1f}:hsvr.arm_park Sheath_Slot_R_1",
          f"{t+4.0:.1f}:hsvr.squeeze 1 0",
          # light pavise onto the back slot (its own back anchor)
          f"{t+5.0:.1f}:hsvr.arm_move 1", f"{t+5.5:.1f}:hsvr.give_weapon {pav}", f"{t+7.0:.1f}:hsvr.sheathe_spawn 2",
          f"{t+8.0:.1f}:hsvr.slot_state"]
    if checks:
        L += [f"{t+8.2:.1f}:hsvr.expect slot_back = 1 pavise hung on his back",
              f"{t+8.3:.1f}:hsvr.expect held_r = 0 knife let go",
              f"{t+8.4:.1f}:hsvr.expect slot_r1 >= 0 (record) belt slot R 1",
              f"{t+8.5:.1f}:hsvr.expect slot_r2 >= 0 (record) belt slot R 2"]
    return t+9.0
def case(kind,cycles):
    L=[f"# Slot anchors of a freed body (crashes 2026-12-09 05:35/06:14 local): knife on the belt + light pavise on the back, then {kind} x{cycles}.",
       "# Pass = the game lives to the end; the log should say 'Freed: slot anchor: its object was freed by the game; dropped' after each body change."]
    if kind!="round": L.append("# fresh (travel leaves the launch without its test room)")
    t=0.5
    for i in range(cycles):
        t=hang(t,L)
        if kind=="round":
            L.append(f"{t:.1f}:hsvr.test_room_open"); t+=2.0
        elif kind=="hub":
            L.append(f"{t:.1f}:open {menu}"); L.append(f"{t+6:.1f}:open {cellar}"); t+=8.0
        elif kind=="size":
            h = "0.95" if i%2==0 else "0.5"
            L += [f"{t:.1f}:hsvr.passport_set Height {h}", f"{t:.2f}:hsvr.passport_set Weight {h}", f"{t+0.1:.1f}:hsvr.player_event Set Character Height",
                  f"{t+0.5:.1f}:hsvr.expect var:Mass_Scale_(Set_in_BP) > 0 (record) his Mass Scale after the size change",
                  f"{t+1.0:.1f}:hsvr.test_room_open"]; t+=3.0
        elif kind=="yard":
            L.append(f"{t:.1f}:open {yard}"); t+=9.0
            t=hang(t,L,wait=False,checks=False)
            L.append(f"{t:.1f}:open {yard}"); t+=9.0
            t=hang(t,L,wait=False,checks=False)
            L.append(f"{t:.1f}:open {cellar}"); t+=2.0
        elif kind=="kill":
            L.append(f"{t:.1f}:hsvr.player_kill"); L.append(f"{t+6:.1f}:hsvr.test_room_open"); t+=8.0
    t=hang(t,L)
    L.append(f"{t:.1f}:hsvr.mark")
    L.append(f"{t+0.2:.1f}:hsvr.expect room_ready = 1 alive after every body change")
    L.append(f"{t+0.5:.1f}:quit")
    open(f"steps-{kind}.txt","w",newline="\n").write("\n".join(L)+"\n")
    return t
for k,c in [("round",6),("hub",4),("size",6),("yard",2),("kill",2)]:
    print(k, case(k,c))

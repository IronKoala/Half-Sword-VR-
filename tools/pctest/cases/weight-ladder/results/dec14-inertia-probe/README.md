# Inertia probe (Dec 14): what Chaos actually does to the held weapon's inertia

## Setup
- Probe build: branch-probe.dll c10b72a6 (773415ff), with dev_inertia_probe=1. Ini: his live 90F8E106.
- Copy: test copy WL1 only, conditioning as shipped.
- Cases: med_axe1h_1h, med_mace2h_1h, med_pollaxe_1h, and droop med_mace1h_1h, 1 run each. All passed (19-21 checks, 69-72 fps).
- The probe reads the weapon's Chaos particle: FBodyInstance+0x160 -> proxy +0x50 -> handle {SOA*, index}.
  - It finds this on the first hold and checks it against the weapon's InvM = 1/GetMass.
  - It logs on pickup, then once a second ("InertiaProbe:"). It writes nothing.
- probe-table.txt is the summary (probe_table.py). The logs are in chunk1/<case>/HalfSwordVR.log.
- **Label bug:** the logs from this build name the wrong hand ("left" for the right hand: g_jh side 0 is the left hand). It is fixed in the commit after the run.

## 1. The formula is the engine's, exactly
- The read InvIConditioning matches the formula (1ca4170, `I'_a = max(I_a, M Eperp_a^2 / 2)`) on every read: worst relative difference 0.0000.
  - The extents E come from the particle's bounds and the connectors of every joint on it.
- The one exception is the pollaxe's pickup read: 0.73 apart. Four joints had just been added, and the engine re-conditions only when the dirty bit is set, the next step. One second later they match.

## 2. Cause: (a) far joint connectors, not (b) bounds
- Every held weapon carries 6-12 no-force joints whose connector on the weapon sits 60-130 cm from its centre of mass, always at item (-5.1, 36.8, -60.7) or nearby.
- These are the mod's own collision-off pairs:
  - ignore_arm_collision: one free joint per arm body;
  - no_collision_pair: helmet and other pairs (the other end is a 0.11 kg body).
- They are created with AddComponentByClass on the pawn at an identity relative transform. So the joint is located at the pawn's root, and SetConstrainedComponents stores that point as each body's connector.
- They carry no force, but conditioning counts every joint's connector. That puts E at 96-128 cm.
- The bounds' half-sizes are the visible weapons': 31-37 cm for the 1H axe, maul and 1H mace, 96 cm for the pollaxe.

| weapon | M kg | bounds half (mass frame) | hold connector from CoM | E with far joints | s across | solver I' across | mod I_mod | solver/mod | measured c_on |
|---|---|---|---|---|---|---|---|---|---|
| 1H axe (med_axe1h) | 1.28 | 37.3/12.1/2.3 | 42.8 | 103.6/12.1/36.9 | 0.034 | 6.9k | 792 | **8.7** | HoldSpike p50 8.6 |
| maul (med_mace2h) | 2.26 | 10.5/6.0/31.1 | 35.1 | 34.5/36.8/95.8 | 0.029-0.031 | 10.4k | 981 | **10.6** | droop 7.9 / 10.2, HoldSpike p50 10.5 |
| pollaxe (med_pollaxe) | 3.73 | 95.8/8.3/5.7 | 67.2 | 128.4/8.3/36.8 | 0.23 -> 0.062 | 30.7k -> 114k | 13107 | 2.3 -> **8.7** | droop 6.9 / 5.3 |
| 1H mace (droop med_mace1h) | 1.68 | 34.3/4.6/4.7 | 42.8 | 103.5/36.9/4.7 | 0.027 | 9.0k | 1018 | **8.8** | droop 9.8 / 9.6 |

- The OFF prediction is raw/mod about the item's cross axes: 1H axe 0.29-0.31, maul 0.30-0.33, pollaxe 0.54, 1H mace 0.24.
  - Measured c_off = true/rot_max: maul 0.30, pollaxe 0.58/0.48, 1H mace 0.25/0.30.
- So both of yesterday's factors are explained.

## 3. Two separate errors in the mod's I_mod
1. **Conditioning, driven by the mod's own far no-collision connectors:** about x6-x9.
   - With those connectors at the weapon (E = bounds and hold point only), the same formula gives I' across = M x 42.8^2 / 2 and similar: 1H axe 1175, maul 1391, 1H mace 1536, pollaxe 17.1k.
   - That is only x1.3-1.5 the mod's I_mod.
2. **The weapons' own raw tensors are not rod-like:** the LARGEST principal value is ABOUT THE HANDLE.
   - Mass-frame x for the 1H axe, 1H mace and pollaxe, z for the maul: the axis the hold connector lies along.
   - bs_joint_inertia takes that largest value as "across", so I_mod is 2-4x the raw cross inertia (raw/mod 0.24-0.54).
- With both fixed, solver/mod = I'_cross / I_mod. Reading s and InvI from the particle (this probe's path) makes the drive exact either way.

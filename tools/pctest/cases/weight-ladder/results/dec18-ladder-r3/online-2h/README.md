# Dec 18: 2H grabs with the left hand reaching for the weapon where it hangs (ONLINE=1)

## Setup
- list-online-2h: 12 2H cells, 3 runs each.
- dll 4e1a98b7. A = his ini 90F8E106 on WL1, B = ini-r3 on WL2, 13:22-13:46Z.
- The old-aim numbers come from the same day's ladder (../A, ../B): left hand at the controller-rigid spot.

## Second hand took / missed (took.txt; "took at" = distance from the handle when it took)

| cell | old aim A | old aim B | online A | online B |
|---|---|---|---|---|
| min_axe2h_2h | 0/3 | 0/3 | 3/3 at 2.0-2.1 cm | 3/3 at 1.7-1.8 cm |
| min_mace2h_2h | 0/3 | 3/3 at 5.1 cm | 3/3 at 2.8 cm | 3/3 at 2.4 cm |
| min_pollaxe_2h | 3/3 at 0.6-4.7 cm | 3/3 at 8.8-9.8 cm | 3/3 at 2.8-3.7 cm | 3/3 at 2.8-2.9 cm |

- The other 9 cells took 3/3 on every side, at 1.3-7.5 cm with the old aim and 1.4-3.9 cm online.
- The "missed squeezes 3" on cells that took is the step that squeezes before the hand reaches: 1 per run, the same everywhere.

## 2H metrics, online vs old aim (table-A/B-online-vs-oldaim.txt)

| cell | online A | online B |
|---|---|---|
| min_axe2h_2h | lag 20.1 cm, trail 89, follow 0.69 | lag 20.7 cm, trail 88.5, follow 0.89 |
| min_mace2h_2h | lag 16.8 cm, trail 73, follow 0.95 | lag 16.3 cm, trail 75, follow 1.00 |

- These two cells are now measured. Before, the second hand never took on A for either, or on B for min_axe2h_2h, so there was nothing to measure.
- Every other 2H cell is within 15% of its old-aim value, except:
  - pollaxe follow/trail (n 3, noisy on both aims): A med -28%, giga +24%; B min trail -27% / follow +24%, giga trail -16%;
  - giga_bastard_2h trail on B: +17%.
- 2H spec checks online: A 8 pass / 6 fail, B 9 / 5. The newly measurable checks fail "2H mace/hammer > 2H axe" at min: the min axe2h follows less than the mace.

"""Which of the game's weapons carries a converted weapon, and so whether it is held in one hand or two.
The same rule as kind_for in mod/HalfSwordCustomWeapon/src/main.cpp (keep the two the same).

From the game's own weapons (HalfSwordDecomp defaults/custom_weapon_hafted.md, sword_dagger_grip_zones.md):
- Hafted weapons are one-handed (grip type 1) up to about 69 cm (old Axe 69 cm 0.85 kg, Tool_Axe_C 47 cm,
  hammers 45 cm, hurlbats 45 cm, maces) and two-handed (grip type 10) from about 70 cm (Tool_Axe_A 70 cm
  1.75 kg, Axe_1..6 83 cm, Axe2H 85 cm, Tool_Axe_B 97 cm, shovels, sickle 95 cm); short heavy ones are
  two-handed too (maul 62 cm 1.5 kg, pickaxes 61 cm 1.5-1.75 kg). Spears and polearms 140 cm and up.
- Swords go by their grip: the game's grips are 8 cm (short sword/dagger, Grip_8), 12 cm (arming, one hand),
  15 cm (bastard, Grip_15) and 20 cm (longsword/greatsword, Grip_20; measured -19.5..0). Boundaries halfway.
"""

HAFTED_TWO_HANDS_CM = 70.0      # a hafted weapon this long or longer takes two hands
HAFTED_HEAVY_CM, HAFTED_HEAVY_KG = 55.0, 1.4  # ... and so does a shorter one this long and this heavy
SPEAR_CM = 160.0                # from here a spear/polearm grip
SPEAR_HEAD_CM = 120.0           # ... and from here when the head is a spear point (game spears 140 cm and up)
DAGGER_CM = 55.0                # a sword shorter than this rides on the knife
SHORT_SWORD_CM, SHORT_GRIP_CM = 65.0, 10.0  # ... and so does a short sword with a dagger's grip (Grip_8 builds to ~57 cm)
BASTARD_GRIP_CM = 17.5          # a grip this long or longer is a longsword's (15 vs 20 cm game grips)


def hafted_kind(total_cm, mass_kg, held=None, spear_head=False, mass_estimated=True):
    """'one' (mace carrier), 'two' (great axe carrier) or 'spear' for a hafted or double-ended weapon. The
    weight counts only when it was typed in (an estimate from the model's volume is too rough to decide by)."""
    if held in ("one", "two", "spear"):
        return held
    if total_cm >= SPEAR_CM or (spear_head and total_cm >= SPEAR_HEAD_CM):
        return "spear"
    if total_cm >= HAFTED_TWO_HANDS_CM or (not mass_estimated and total_cm >= HAFTED_HEAVY_CM
                                            and (mass_kg or 0) >= HAFTED_HEAVY_KG):
        return "two"
    return "one"


def sword_kind(total_cm, grip_cm, two_hand_grip_cm=14.0):
    """'dagger', 'arming', 'bastard' or 'longsword' for a sword."""
    if total_cm < DAGGER_CM or (total_cm < SHORT_SWORD_CM and grip_cm < SHORT_GRIP_CM):
        return "dagger"
    if grip_cm < two_hand_grip_cm:
        return "arming"
    return "bastard" if grip_cm < BASTARD_GRIP_CM else "longsword"

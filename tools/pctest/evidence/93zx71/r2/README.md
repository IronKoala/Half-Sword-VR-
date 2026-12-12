# Pavise strap round 2 (thread 93zx71, 2026-12-11)

dll: branch head 7ea8c3b9 (d0e5a4b1 hand_at laid + merge of pjl86y 5fd8fcc), built clean in C:\dev\hsvr-93zx71,
SHA1 5589D55CAAFB492A260F399C13A9EC687BC35686. Copy C:\HSTest\G, offscreen, one shared launch, all 72 fps.
List tools/pctest/cases/pavise-strap/list-r2.txt. Full logs: private\suite-93zx71-r2 on the PC.

| case | result |
|---|---|
| remount_far_palm | pass 1/1 |
| remount_far_palm_b | pass 1/1 |
| grip_twist_fist | pass 13/13 |

remount_far_palm (both runs alike):

    34.013 Test: hsvr.hand_at right hand to on his back: palm 0.1 cm off it
    35.014 Test: hsvr.hand_at right hand, laid: the shield onto the other forearm: shield 17.8 cm from the forearm's middle
    36.027 Test: hsvr.hand_at right hand, laid: the shield on the other forearm: shield 3.0 cm from the forearm's middle
    38.041 Test: hsvr.hand_at right hand, laid: the shield on the other forearm: shield 0.4 cm from the forearm's middle
    39.024 Pavise: right hand let go of the strap by the other forearm: palm 20.5 cm, the shield 0.4 cm from it
    39.025 Pavise: right hand let go of the lower strap 0.4 cm from the left forearm: Shield_Pavise_Light_C_2147481710 mounted there, that hand free
    42.315 EXPECT PASS: mount_off_l >= 0 (is 0.923535)

remount_far_palm_b: shield 17.6 -> 3.1 -> 0.6 -> 0.7 cm; let go "palm 20.5 cm, the shield 0.5 cm from it", mounted; mount_off_l 1.07.

grip_twist_fist:

    EXPECT PASS: strap_r = 1 (is 1) - B1: in the hand by the strap
    EXPECT PASS: mount_handle_l = 1 (is 1) - grip: fist on a handle, strapped on
    EXPECT PASS: item_wrap_l = 1 (is 1) - grip: fingers wrap the handle, measured
    EXPECT PASS: item_wrap_l = 1 (is 1) - fist: fingers wrap the handle (measured)

Not installed from this session (see the thread report).

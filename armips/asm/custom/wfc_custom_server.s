.nds

// Custom WFC server NoSSL URL patches in Overlay 0 (OV 0 is decompressed by scripts/make.py).
// Related build-integrated WFC patches:
//   - src/wfc_autofriend.c + armhooks (0000 hook_recv_buddy_msg 021EED18 bl)
//   - bytereplacement (ARM9 0x0202C318 = 32 slots, OV 44 0x0222A536 & 0x0222C0C2)
//   - scripts/patch_scripts.py via narcs.mk (a/0/1/2[164] @ 0x2c6 = ff ff)
// Keep 0x022167F0 ("http://") and 0x022167F8 ("https://") untouched!

.open "base/overlay/overlay_0000.bin", 0x021E5900

.org 0x0221643C
    .ascii "http://nas.test.nintendowifi.net/ac"
    .byte 0, 0

.org 0x02216484
    .ascii "http://nas.nintendowifi.net/ac"
    .byte 0, 0

.org 0x022169FC
    .ascii "http://nas.nintendowifi.net/ac"
    .byte 0, 0

.org 0x02216B30
    .ascii "http://nas.nintendowifi.net/ac"
    .byte 0, 0

.org 0x02217938
    .ascii "http://nas.test.nintendowifi.net/ac"
    .byte 0, 0

.org 0x02217960
    .ascii "http://nas.dev.nintendowifi.net/ac"
    .byte 0, 0

.org 0x02217984
    .ascii "http://nas.nintendowifi.net/ac"
    .byte 0, 0

.org 0x022179B0
    .ascii "http:///download"
    .byte 0, 0

.org 0x022179C4
    .ascii "http://%s/download"
    .byte 0, 0

.close

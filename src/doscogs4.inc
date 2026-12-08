; ================================================================
; GS/OS95: the CoGS card's network tools (doscogs.inc, bank X11) and the
; MS-DOS prompt (dos.inc, this bank). The command table jumps to c4_,
; the tools call the prompt's routines through xf_.
; ================================================================
c4_ping:    JSLF xf_c_ping
        rts
c4_nslook:  JSLF xf_c_nslook
        rts
c4_ipcfg:   JSLF xf_c_ipcfg
        rts
c4_tracert: JSLF xf_c_tracert
        rts
c4_port:    JSLF xf_c_port
        rts
c4_myip:    JSLF xf_c_myip
        rts
c4_nettest: JSLF xf_c_nettest
        rts
xf_x4_put:      jsr x4_put
        rtl
xf_x4_nl:       jsr x4_nl
        rtl
xf_d_msg:       jsr d_msg
        rtl
xf_d_spc:       jsr d_spc
        rtl
xf_d_2d:        jsr d_2d
        rtl
xf_d_hex2:      jsr d_hex2
        rtl
xf_d_ip:        jsr d_ip
        rtl
xf_d_host:      jsr d_host
        rtl
xf_d_phost:     jsr d_phost
        rtl
xf_d_resol:     jsr d_resol
        rtl
xf_d_ms:        jsr d_ms
        rtl
xf_d4_mul:      jsr d4_mul
        rtl
xf_d4_div:      jsr d4_div
        rtl
xf_d_neterr:    jsr d_neterr
        rtl
xf_d_ping:      jsr d_ping
        rtl
xf_d_nslook:    jsr d_nslook
        rtl
xf_d_ipcfg:     jsr d_ipcfg
        rtl

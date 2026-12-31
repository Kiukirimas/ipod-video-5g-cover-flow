/* Enganches en ensamblador. Licencia: GPL-2.0-or-later. */
 .syntax unified
 .arm
 .section .text.v_vis,"ax"
 .global v_vis, S, ruta, rutadb, rutat, nombre, RESNEXT
v_vis: push {r0-r3,ip,lr}
 bl h_vis
 pop {r0-r3,ip,lr}
 push {r4,r5,r6,lr}
 b VISNEXT
S: .word 0
ruta: .asciz "iPod_Control\\Artwork\\F1029_1.ithmb"
 .align 2
 .section .text.cfdat,"ax"
rutadb: .asciz "iPod_Control\\Artwork\\ArtworkDB"
rutat: .asciz "iPod_Control\\Artwork\\F102X"
nombre: .asciz "Cover Flow"
 .align 2
RESNEXT: push {r3,r4,r5,r6,r7,lr}
 b RESCONT

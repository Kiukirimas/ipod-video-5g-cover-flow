"""menus.py: que listas pasan a media pantalla"""
from arbol import *
NO=(24972,24537)            # Clock y About: su contenido no cabe a media pantalla
EXTRA=(24493,24494,24495)   # listas con encabezado
def menus():
    for q,w in els(24085):
        i=sh(w[2])
        if i in V:
            c=[x[0] for _,x in els(i)]
            if i in NO:continue
            if i in EXTRA or c[:2]==[0x1f00,0x1180] or c[1:3]==[0x1f00,0x1180]:yield q,i
    for padre in(13957,27905,30208):    # Calendar, Contacts y Notes crean sus listas aparte
        for q,w in els(padre):
            i=sh(w[2])
            if i in V and [x[0] for _,x in els(i)][:2]==[0x1f00,0x1180]:yield q,i

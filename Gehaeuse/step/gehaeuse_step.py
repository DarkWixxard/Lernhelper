# ============================================================
# STEP-DATEIEN FÜR DIE GEHÄUSE (für SolidWorks, Fusion 360, FreeCAD ...)
#
# Baut dieselben Gehäuse wie die OpenSCAD-Dateien, aber als echte
# Volumenkörper (CadQuery) und speichert sie als STEP.
#
# Aufruf:  python gehaeuse_step.py
# Braucht: pip install cadquery
#
# Die Maße stehen unten in WAVESHARE und CYD und entsprechen den
# Vorgaben in den .scad-Dateien.
# ============================================================

import cadquery as cq

# ------------------------------------------------------------
# Maße
# ------------------------------------------------------------

GEMEINSAM = dict(
    deckel=1.6, boden=1.6, spiel=0.4, ecke_r=6, fase=1.2,
    schraube_vor=1.7, schraube_loch=2.4, schraube_kopf=4.2,
    schalter_l=8.8,
)

WAVESHARE = dict(
    GEMEINSAM,
    name="waveshare",
    platine_l=106.1, platine_b=67.8, platine_d=1.6,
    display_h=4.8, bauteile_h=6.0,
    bild_l=95.5, bild_b=54.5, bild_mitte_x=53, bild_mitte_y=31.5,
    usb_seite="links", usb_mitten=(12.9, 32.9), usb_breite=14,
    akku_l=80, akku_b=50, akku_d=6,
    rand=5.0, extra=0, schraube_abst=1.8,
    # Abstandshalter aus Messing auf der Rückseite des Boards
    stift_h=6.0, stift_abst=3.7, saeule_d=7.0, stift_loch=2.9, stift_kopf=5.2, stift_senk=2.0,
    schalter_x=91,
    # Schlitz für die microSD-Karte in der unteren Wand, mit Mulde außen
    # Taster BOOT und RESET: Löcher im Boden mit Röhrchen
    # gerundete Außenkanten (vorne/hinten) und Fuge, breitere Fensterschräge
    kante_r=2.0, fuge_r=0.6, fase=1.6,
    taster_x=(47.6, 58.7), taster_y=2.8, taster_loch=3.0, taster_h=6.5,
    schraube_vor=1.9,
    sd_mitte=83, sd_breite=16, sd_tiefe=3.5, mulde_breite=26, mulde_tiefe=2.5,
    text_groesse=8,
)

CYD = dict(
    GEMEINSAM,
    name="cyd",
    platine_l=86, platine_b=50, platine_d=1.6,
    display_h=4.6, bauteile_h=4.5,
    bild_l=60, bild_b=45.5, bild_mitte_x=40, bild_mitte_y=25,
    usb_seite="links", usb_mitten=(25,), usb_breite=13,
    akku_l=60, akku_b=40, akku_d=6,
    rand=5.6, extra=13, schraube_abst=1.9, stuetze=4.0,
    lader=(28, 17.5), wandler=(12, 11),
    text_groesse=6,
)


# ------------------------------------------------------------
# Hilfen
# ------------------------------------------------------------

def quader(x, y, z, l, b, h):
    """Quader mit Ecke bei (x, y, z)"""
    return cq.Workplane("XY").box(l, b, h, centered=False).translate((x, y, z))


def abgerundet(x, y, z, l, b, h, r):
    return (cq.Workplane("XY").box(l, b, h, centered=False)
            .edges("|Z").fillet(r).translate((x, y, z)))


def zylinder(x, y, z, d, h):
    return cq.Workplane("XY").circle(d / 2).extrude(h).translate((x, y, z))


def masse(p):
    m = dict(p)
    m["innen_l"] = p["platine_l"] + 2 * p["spiel"] + p["extra"]
    m["innen_b"] = p["platine_b"] + 2 * p["spiel"]
    m["aussen_l"] = m["innen_l"] + 2 * p["rand"]
    m["aussen_b"] = m["innen_b"] + 2 * p["rand"]
    m["h_vorne"] = p["platine_d"] + p["display_h"] + 0.2 + p["deckel"]
    m["h_hinten"] = p["boden"] + p["akku_d"] + 0.5 + p["bauteile_h"]
    m["px"] = m["py"] = p["spiel"]
    m["boden_z"] = -m["h_hinten"] + p["boden"]
    a = p["schraube_abst"]
    m["schrauben"] = [(-a, -a), (m["innen_l"] + a, -a),
                      (-a, m["innen_b"] + a), (m["innen_l"] + a, m["innen_b"] + a)]
    return m


def aussenform(m, z0, h, r_unten=0, r_oben=0):
    """Außenform; mit r_unten / r_oben werden die Kanten unten / oben gerundet"""
    teil = abgerundet(-m["rand"], -m["rand"], z0, m["aussen_l"], m["aussen_b"], h, m["ecke_r"])
    if r_oben:
        teil = teil.faces(">Z").edges().fillet(r_oben)
    if r_unten:
        teil = teil.faces("<Z").edges().fillet(r_unten)
    return teil


def halterung(m, x, y, l, b, h=2.0, ecke=4.0):
    """Niedrige Leisten um ein Teil, Ecken offen für Kabel"""
    rahmen = quader(x - 1, y - 1, m["boden_z"], l + 2, b + 2, h)
    rahmen = rahmen.cut(quader(x, y, m["boden_z"] - 0.1, l, b, h + 0.2))
    rahmen = rahmen.cut(quader(x - 1.1, y - 1.1, m["boden_z"] - 0.1, ecke, ecke, h + 0.2))
    rahmen = rahmen.cut(quader(x + l - ecke + 1.1, y + b - ecke + 1.1, m["boden_z"] - 0.1, ecke, ecke, h + 0.2))
    return rahmen


# ------------------------------------------------------------
# Vorne
# ------------------------------------------------------------

def vorne(m):
    teil = aussenform(m, 0, m["h_vorne"], m.get("fuge_r", 0), m.get("kante_r", 0))
    teil = teil.cut(quader(0, 0, -0.1, m["innen_l"], m["innen_b"], m["h_vorne"] - m["deckel"] + 0.1))

    # Fenster: unten so groß wie das Bild, nach außen schräg größer
    mx = m["px"] + m["bild_mitte_x"]
    my = m["py"] + m["bild_mitte_y"]
    z0 = m["h_vorne"] - m["deckel"]
    f = m["fase"]
    fenster = (cq.Workplane("XY").workplane(offset=z0 - 0.01)
               .center(mx, my).rect(m["bild_l"], m["bild_b"])
               .workplane(offset=m["deckel"] + 0.02).rect(m["bild_l"] + 2 * f, m["bild_b"] + 2 * f)
               .loft())
    teil = teil.cut(fenster)

    for (x, y) in m["schrauben"]:
        teil = teil.cut(zylinder(x, y, -0.1, m["schraube_vor"], m["h_vorne"] - 1))

    # Platz für dicke USB-Stecker (nur Waveshare)
    if "stift_h" in m:
        for mitte in m["usb_mitten"]:
            teil = teil.cut(wand_oeffnung(m, m["usb_seite"], mitte, m["usb_breite"],
                                          -0.1, m["platine_d"] + 0.8))
    # Mulde am SD-Schlitz geht ein Stück in den Rahmen hinein
    if "sd_mitte" in m:
        teil = teil.cut(sd_mulde(m, -0.1, 2))
    return teil


# ------------------------------------------------------------
# Hinten
# ------------------------------------------------------------

def wand_oeffnung(m, seite, mitte, breite, z_unten, z_oben):
    h = z_oben - z_unten
    r = m["rand"]
    if seite == "unten":
        return quader(m["px"] + mitte - breite / 2, -r - 0.1, z_unten, breite, r + 0.2, h)
    if seite == "oben":
        return quader(m["px"] + mitte - breite / 2, m["innen_b"] - 0.1, z_unten, breite, r + 0.2, h)
    if seite == "links":
        return quader(-r - 0.1, m["py"] + mitte - breite / 2, z_unten, r + 0.2, breite, h)
    return quader(m["innen_l"] - 0.1, m["py"] + mitte - breite / 2, z_unten, r + 0.2, breite, h)


def sd_mulde(m, z_unten, z_oben):
    """Flache Mulde außen in der unteren Wand am SD-Schlitz"""
    b = m["mulde_breite"]
    return quader(m["px"] + m["sd_mitte"] - b / 2, -m["rand"] - 0.1, z_unten,
                  b, m["mulde_tiefe"] + 0.1, z_oben - z_unten)


def hinten(m):
    teil = aussenform(m, -m["h_hinten"], m["h_hinten"], m.get("kante_r", 0), m.get("fuge_r", 0))
    teil = teil.cut(quader(0, 0, m["boden_z"], m["innen_l"], m["innen_b"], m["h_hinten"]))

    if "stift_h" in m:
        # Säulen unter den Abstandshaltern des Boards (Waveshare)
        a = m["stift_abst"]
        stifte = [(m["px"] + x, m["py"] + y)
                  for x in (a, m["platine_l"] - a) for y in (a, m["platine_b"] - a)]
        saeule_h = -m["boden_z"] - m["stift_h"]
        for (x, y) in stifte:
            teil = teil.union(zylinder(x, y, m["boden_z"] - 0.1, m["saeule_d"], saeule_h + 0.1))
    else:
        # Stützen unter den Ecken der Platine (CYD)
        stifte = []
        s = m["stuetze"]
        for x in (m["px"], m["px"] + m["platine_l"] - s):
            for y in (m["py"], m["py"] + m["platine_b"] - s):
                teil = teil.union(quader(x, y, m["boden_z"], s, s, -m["boden_z"]))

    # Akku
    if m["name"] == "cyd":
        akku_x = m["px"] + 1
    else:
        akku_x = 2
    akku_y = (m["innen_b"] - m["akku_b"]) / 2
    teil = teil.union(halterung(m, akku_x, akku_y, m["akku_l"], m["akku_b"]))

    # Lader und Wandler (nur CYD)
    if "lader" in m:
        ll, lb = m["lader"]
        lader_x = m["innen_l"] - ll - 0.3
        lader_y = 6
        wl, wb = m["wandler"]
        teil = teil.union(halterung(m, lader_x, lader_y, ll, lb))
        teil = teil.union(halterung(m, lader_x, m["innen_b"] - wb - 8, wl, wb))
        # USB-C des Laders
        usbc = (cq.Workplane("YZ").workplane(offset=m["innen_l"] - 0.1)
                .center(lader_y + lb / 2, m["boden_z"] + 2.6).slot2D(5.2 + 4.6, 4.6)
                .extrude(m["rand"] + 0.2))
        teil = teil.cut(usbc)
        schalter_y = m["innen_b"] - 11

    # Führung für den Schalter, der Hebel geht durch die Wand.
    # Der Schalter liegt auf dem Boden, sein Hebel sitzt 1,8 mm darüber.
    sl = m["schalter_l"]
    if "schalter_x" in m:
        # Waveshare: untere Wand
        sx = m["schalter_x"]
        fuehrung = quader(sx - sl / 2 - 1.5, 0, m["boden_z"], sl + 3, 4.5, 6.5)
        fuehrung = fuehrung.cut(quader(sx - sl / 2, -0.1, m["boden_z"], sl, 4.7, 7))
        teil = teil.union(fuehrung)
        teil = teil.cut(quader(sx - 3.5, -m["rand"] - 0.1, m["boden_z"] + 0.3, 7, m["rand"] + 0.2, 3))
    else:
        # CYD: rechte Wand
        fuehrung = quader(m["innen_l"] - 4.5, schalter_y - sl / 2 - 1.5, m["boden_z"], 4.5, sl + 3, 6.5)
        fuehrung = fuehrung.cut(quader(m["innen_l"] - 4.6, schalter_y - sl / 2, m["boden_z"], 4.2, sl, 7))
        teil = teil.union(fuehrung)
        teil = teil.cut(quader(m["innen_l"] - 0.1, schalter_y - 3.5, m["boden_z"] + 0.3, m["rand"] + 0.2, 7, 3))

    # USB-Buchsen des Displays
    for mitte in m["usb_mitten"]:
        teil = teil.cut(wand_oeffnung(m, m["usb_seite"], mitte, m["usb_breite"],
                                      -m["bauteile_h"] - 0.5, 0.1))

    # Taster BOOT und RESET (Waveshare): Röhrchen und Loch durch den Boden
    if "taster_x" in m:
        for tx in m["taster_x"]:
            x, y = m["px"] + tx, m["py"] + m["taster_y"]
            rohr_h = -m["boden_z"] - m["taster_h"] - 1
            teil = teil.union(zylinder(x, y, m["boden_z"] - 0.1, m["taster_loch"] + 2.4, rohr_h + 0.1))
            teil = teil.cut(zylinder(x, y, -m["h_hinten"] - 0.1, m["taster_loch"], m["h_hinten"]))

    # microSD-Karte (Waveshare): Schlitz durch die untere Wand, Mulde außen
    if "sd_mitte" in m:
        teil = teil.cut(wand_oeffnung(m, "unten", m["sd_mitte"], m["sd_breite"], -m["sd_tiefe"], 0.1))
        teil = teil.cut(sd_mulde(m, -m["sd_tiefe"] - 3, 0.1))

    # Schrauben M2,5 in die Abstandshalter (Waveshare)
    for (x, y) in stifte:
        teil = teil.cut(zylinder(x, y, -m["h_hinten"] - 0.1, m["stift_loch"], m["h_hinten"]))
        teil = teil.cut(zylinder(x, y, -m["h_hinten"] - 0.1, m["stift_kopf"], m["stift_senk"] + 0.1))

    # Schrauben: Durchgang und Senkung
    for (x, y) in m["schrauben"]:
        teil = teil.cut(zylinder(x, y, -m["h_hinten"] - 0.1, m["schraube_loch"], m["h_hinten"] + 0.2))
        teil = teil.cut(zylinder(x, y, -m["h_hinten"] - 0.1, m["schraube_kopf"], m["h_hinten"] - 4 + 0.1))

    # Schriftzug auf der Rückseite (gespiegelt, damit er von hinten lesbar ist)
    try:
        text = (cq.Workplane("XY").workplane(offset=-m["h_hinten"] - 0.1)
                .center(m["innen_l"] / 2 if m["name"] != "cyd" else m["aussen_l"] / 2 - m["rand"],
                        m["innen_b"] / 2)
                .text("LERNHELPER", m["text_groesse"], 0.7, kind="bold", halign="center", valign="center")
                .mirror("YZ", (m["innen_l"] / 2 if m["name"] != "cyd" else m["aussen_l"] / 2 - m["rand"], 0, 0)))
        teil = teil.cut(text)
    except Exception as e:
        print("Schriftzug weggelassen:", e)
    return teil


# ------------------------------------------------------------
# Speichern
# ------------------------------------------------------------

def speichern(p):
    m = masse(p)
    v = vorne(m)
    h = hinten(m)
    name = p["name"]
    cq.exporters.export(v, f"lernhelper_{name}_vorne.step")
    cq.exporters.export(h, f"lernhelper_{name}_hinten.step")

    # Beide Teile zusammengebaut (vorne liegt auf hinten)
    baugruppe = cq.Assembly(name=f"lernhelper_{name}")
    baugruppe.add(h, name="hinten", color=cq.Color(0.75, 0.75, 0.75))
    baugruppe.add(v, name="vorne", color=cq.Color(0.27, 0.51, 0.71))
    baugruppe.export(f"lernhelper_{name}_zusammen.step")

    for t, teil in (("vorne", v), ("hinten", h)):
        bb = teil.val().BoundingBox()
        print(f"{name} {t}: {bb.xlen:.1f} x {bb.ylen:.1f} x {bb.zlen:.1f} mm, "
              f"Volumen {teil.val().Volume() / 1000:.1f} cm³")


if __name__ == "__main__":
    speichern(WAVESHARE)
    speichern(CYD)

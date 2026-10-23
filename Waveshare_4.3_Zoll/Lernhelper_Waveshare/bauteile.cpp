// ============================================================
// ELEKTROTECHNIK: BAUTEILE
//
// Jede Karte zeigt ein Bauteil mit Schaltzeichen,
// Formelzeichen, Einheit, Formel und einer kurzen Erklärung.
//
//   +--------------------------------+
//   | <          BAUTEILE            |
//   |  Widerstand        --[___]--   |
//   |  Formelzeichen: R              |
//   |  Einheit: Ohm (Ω)              |
//   |  U = R * I                     |
//   |  Begrenzt den Strom im         |
//   |  Stromkreis. ...               |
//   | [< Zurück]   1 / 71 [Weiter >] |
//   +--------------------------------+
// ============================================================

#include <math.h>
#include "screens.h"
#include "zeichnen.h"


// ------------------------------------------------------------
// Bauteile
// ------------------------------------------------------------

// Welches Schaltzeichen gezeichnet werden soll
enum class Symbol
{
    Widerstand,
    Potentiometer,
    NTC,
    PTC,
    LDR,
    Varistor,
    Kondensator,
    Elko,
    Spule,
    Quarz,
    Diode,
    ZDiode,
    Freilaufdiode,
    LED,
    Fotodiode,
    Transistor,
    PNP,
    MOSFET,
    Thyristor,
    Triac,
    Optokoppler,
    OPV,
    Spannungsregler,
    Lampe,
    Batterie,
    Solarzelle,
    Wechselspannung,
    Schalter,
    Taster,
    Relais,
    Sicherung,
    Motor,
    Generator,
    Transformator,
    Lautsprecher,
    Mikrofon,
    Summer,
    Antenne,
    Voltmeter,
    Amperemeter,
    Masse,
    UND,
    ODER,
    NICHT,
    // Neu: weitere Bauteile
    Schottky,
    Kapazitaetsdiode,
    Brueckengleichrichter,
    DIAC,
    IGBT,
    PMOSFET,
    JFET,
    Darlington,
    Oeffner,
    Wechsler,
    Reedkontakt,
    Drehkondensator,
    Trimmpoti,
    SpuleMitKern,
    Akku,
    Glimmlampe,
    Wattmeter,
    Ohmmeter,
    Shunt,
    Ferritperle,
    Thermoelement,
    NAND,
    NOR,
    XOR,
    XNOR,
    SchmittTrigger,
    NE555
};

struct Bauteil
{
    const char *name;         // höchstens ca. 16 Zeichen
    Symbol      symbol;
    const char *formelzeichen;
    const char *einheit;
    const char *formel;
    const char *erklaerung;   // höchstens 3 Zeilen auf dem CYD
};

// Umlaute, Ω und λ sind erlaubt, die eigene Schrift (lernfont)
// enthält sie. "-" heißt: Das Bauteil hat keinen eigenen
// Kennwert mit Einheit.
static const Bauteil BAUTEILE[] =
{
    {
        "Widerstand", Symbol::Widerstand,
        "R", "Ohm (Ω)",
        "U = R * I",
        "Begrenzt den Strom im Stromkreis. Je größer R, "
        "desto kleiner der Strom bei gleicher Spannung."
    },
    {
        "Potentiometer", Symbol::Potentiometer,
        "R", "Ohm (Ω)",
        "U2 = U * R2 / R",
        "Einstellbarer Widerstand mit Schleifer. Damit kann "
        "man eine Teilspannung abgreifen, z. B. für Lautstärke."
    },
    {
        "NTC", Symbol::NTC,
        "R", "Ohm (Ω)",
        "warm: R kleiner",
        "Heißleiter: Sein Widerstand sinkt, wenn er wärmer "
        "wird. Wird oft als Temperatursensor verwendet."
    },
    {
        "PTC", Symbol::PTC,
        "R", "Ohm (Ω)",
        "warm: R größer",
        "Kaltleiter: Sein Widerstand steigt mit der Temperatur. "
        "Dient z. B. als selbst rückstellende Sicherung."
    },
    {
        "LDR", Symbol::LDR,
        "R", "Ohm (Ω)",
        "hell: R kleiner",
        "Fotowiderstand: Je mehr Licht auf ihn fällt, desto "
        "kleiner ist sein Widerstand."
    },
    {
        "Kondensator", Symbol::Kondensator,
        "C", "Farad (F)",
        "Q = C * U",
        "Speichert Ladung zwischen zwei Platten. Gleichstrom "
        "sperrt er, Wechselstrom lässt er durch."
    },
    {
        "Elko", Symbol::Elko,
        "C", "Farad (F)",
        "Q = C * U",
        "Elektrolytkondensator mit großer Kapazität. Er ist "
        "gepolt: Plus an Plus, sonst kann er platzen."
    },
    {
        "Spule", Symbol::Spule,
        "L", "Henry (H)",
        "U = L * dI/dt",
        "Gewickelter Draht. Speichert Energie im Magnetfeld "
        "und wehrt sich gegen schnelle Stromänderungen."
    },
    {
        "Diode", Symbol::Diode,
        "D", "-",
        "UF = ca. 0,7 V",
        "Lässt Strom nur in Pfeilrichtung durch. Bei Silizium "
        "fallen in Durchlassrichtung etwa 0,7 V ab."
    },
    {
        "Z-Diode", Symbol::ZDiode,
        "UZ", "Volt (V)",
        "Rv = (U - UZ) / I",
        "Wird in Sperrrichtung betrieben. Ab der Z-Spannung UZ "
        "leitet sie und hält die Spannung fast konstant."
    },
    {
        "Freilaufdiode", Symbol::Freilaufdiode,
        "D", "-",
        "U = -L * dI/dt",
        "Parallel zu Spule oder Relais, Strich an Plus. Fängt "
        "beim Abschalten die hohe Induktionsspannung ab."
    },
    {
        "LED", Symbol::LED,
        "D", "-",
        "Rv = (U - UF) / I",
        "Leuchtdiode: leuchtet, wenn Strom in Durchlassrichtung "
        "fließt. Braucht immer einen Vorwiderstand Rv."
    },
    {
        "NPN-Transistor", Symbol::Transistor,
        "T", "-",
        "IC = B * IB",
        "Verstärker und Schalter. Ein kleiner Basisstrom IB "
        "steuert einen großen Kollektorstrom IC (hier NPN)."
    },
    {
        "PNP-Transistor", Symbol::PNP,
        "T", "-",
        "IC = B * IB",
        "Wie NPN, aber umgekehrt gepolt: Emitter an Plus, "
        "der Pfeil zeigt hinein. Leitet bei negativer Basis."
    },
    {
        "Lampe", Symbol::Lampe,
        "P", "Watt (W)",
        "P = U * I",
        "Wandelt elektrische Energie in Licht und Wärme um. "
        "P sagt, wie viel Energie pro Sekunde umgesetzt wird."
    },
    {
        "Batterie", Symbol::Batterie,
        "U", "Volt (V)",
        "Q = I * t",
        "Liefert Gleichspannung aus chemischer Energie. Langer "
        "Strich = Pluspol, kurzer dicker Strich = Minuspol."
    },
    {
        "AC-Quelle", Symbol::Wechselspannung,
        "U", "Volt (V)",
        "f = 1 / T",
        "Wechselspannungsquelle: Die Spannung wechselt ständig "
        "die Richtung. Steckdose: 230 V mit 50 Hz."
    },
    {
        "Schalter", Symbol::Schalter,
        "S", "-",
        "offen: I = 0",
        "Öffnet oder schließt den Stromkreis. Er wird immer "
        "im Ruhezustand gezeichnet, hier also offen."
    },
    {
        "Taster", Symbol::Taster,
        "S", "-",
        "nur gedrückt: zu",
        "Schließt nur, solange man drückt. Beim Loslassen "
        "öffnet eine Feder den Kontakt wieder."
    },
    {
        "Relais", Symbol::Relais,
        "K", "-",
        "Spule an: Kontakt zu",
        "Ein Elektromagnet betätigt den Schalter. Ein kleiner "
        "Steuerstrom schaltet einen getrennten Laststrom."
    },
    {
        "Sicherung", Symbol::Sicherung,
        "F", "Ampere (A)",
        "I > IN: aus",
        "Schützt Leitungen. Ist der Strom zu groß (über IN), "
        "schmilzt der Draht und trennt den Kreis."
    },
    {
        "Motor", Symbol::Motor,
        "M", "Watt (W)",
        "P = U * I",
        "Wandelt elektrische Energie in Bewegung um. Grundlage: "
        "Kraft auf einen Leiter mit Strom im Magnetfeld."
    },
    {
        "Generator", Symbol::Generator,
        "G", "Watt (W)",
        "P = U * I",
        "Wandelt Bewegung in elektrische Energie um: Eine Spule "
        "dreht sich im Magnetfeld (Induktion)."
    },
    {
        "Transformator", Symbol::Transformator,
        "T", "-",
        "U1 / U2 = N1 / N2",
        "Wandelt Wechselspannung um, z. B. 230 V in 12 V. "
        "Die Windungszahlen N geben das Verhältnis vor."
    },
    {
        "Lautsprecher", Symbol::Lautsprecher,
        "B", "Ohm (Ω)",
        "P = U * I",
        "Wandelt elektrische Schwingungen in Schall um. Eine "
        "Spule im Magnetfeld bewegt die Membran."
    },
    {
        "Voltmeter", Symbol::Voltmeter,
        "U", "Volt (V)",
        "parallel messen",
        "Misst die Spannung. Wird parallel zum Bauteil "
        "angeschlossen und hat einen sehr großen Innenwiderstand."
    },
    {
        "Amperemeter", Symbol::Amperemeter,
        "I", "Ampere (A)",
        "in Reihe messen",
        "Misst den Strom. Wird in Reihe geschaltet und hat "
        "einen sehr kleinen Innenwiderstand."
    },
    {
        "Masse / Erde", Symbol::Masse,
        "-", "Volt (V)",
        "U = 0 V",
        "Bezugspunkt mit 0 V für alle Spannungen. Alle "
        "Masse-Zeichen im Schaltplan sind verbunden."
    },

    // --- Neu: Halbleiter, Sensoren, Digitaltechnik -------
    {
        "Varistor", Symbol::Varistor,
        "R", "Ohm (Ω)",
        "hohe U: R klein",
        "Spannungsabhängiger Widerstand. Bei zu hoher "
        "Spannung leitet er stark und schützt so die Schaltung."
    },
    {
        "Quarz", Symbol::Quarz,
        "f", "Hertz (Hz)",
        "f = 1 / T",
        "Schwingt sehr genau auf einer Frequenz. Taktgeber "
        "für Uhren und Mikrocontroller, z. B. 16 MHz."
    },
    {
        "Fotodiode", Symbol::Fotodiode,
        "D", "-",
        "mehr Licht: mehr I",
        "Wird in Sperrrichtung betrieben. Fällt Licht darauf, "
        "fließt ein kleiner Strom. Z. B. in Fernbedienungen."
    },
    {
        "MOSFET", Symbol::MOSFET,
        "T", "-",
        "UGS > Uth: an",
        "Schalter, der über die Spannung am Gate gesteuert "
        "wird. Er braucht fast keinen Steuerstrom (hier N-Kanal)."
    },
    {
        "Thyristor", Symbol::Thyristor,
        "V", "-",
        "Zündimpuls: an",
        "Diode, die erst nach einem Impuls am Gate leitet. "
        "Sie bleibt an, bis der Strom fast null wird."
    },
    {
        "Triac", Symbol::Triac,
        "V", "-",
        "Zündimpuls: an",
        "Schalter für Wechselstrom: leitet nach dem Zünden "
        "in beide Richtungen. Steckt z. B. in Lichtdimmern."
    },
    {
        "Optokoppler", Symbol::Optokoppler,
        "U", "-",
        "LED an: T leitet",
        "Eine LED leuchtet auf einen Fototransistor. Das "
        "Signal kommt rüber, die Stromkreise bleiben getrennt."
    },
    {
        "OPV", Symbol::OPV,
        "V", "-",
        "Ua = V * (U+ - U-)",
        "Operationsverstärker: verstärkt den Unterschied "
        "zwischen + und - Eingang sehr stark."
    },
    {
        "Spannungsregler", Symbol::Spannungsregler,
        "U", "Volt (V)",
        "Uein > Uaus + 2 V",
        "Macht aus einer höheren Spannung eine feste, z. B. "
        "7805: 5 V. Der Rest wird zu Wärme."
    },
    {
        "Solarzelle", Symbol::Solarzelle,
        "U", "Volt (V)",
        "P = U * I",
        "Wandelt Licht direkt in Strom um. Eine Zelle liefert "
        "etwa 0,5 V, viele in Reihe ergeben ein Modul."
    },
    {
        "Mikrofon", Symbol::Mikrofon,
        "B", "-",
        "Schall → Spannung",
        "Eine Membran wird vom Schall bewegt und erzeugt "
        "eine kleine Wechselspannung."
    },
    {
        "Summer", Symbol::Summer,
        "B", "-",
        "U an: Ton",
        "Macht einen Ton, wenn Spannung anliegt. Ein aktiver "
        "Summer hat den Tongeber schon eingebaut."
    },
    {
        "Antenne", Symbol::Antenne,
        "λ", "Meter (m)",
        "λ = c / f",
        "Sendet und empfängt Funkwellen, z. B. für WLAN. "
        "Ihre Länge passt zur Wellenlänge λ."
    },
    {
        "UND-Gatter", Symbol::UND,
        "&", "-",
        "Y = A · B",
        "Der Ausgang Y ist nur 1, wenn alle Eingänge 1 sind. "
        "Sonst ist er 0."
    },
    {
        "ODER-Gatter", Symbol::ODER,
        "≥1", "-",
        "Y = A + B",
        "Der Ausgang Y ist 1, wenn mindestens ein Eingang "
        "1 ist. Nur wenn alle 0 sind, ist er 0."
    },
    {
        "NICHT-Gatter", Symbol::NICHT,
        "1", "-",
        "Y = nicht A",
        "Kehrt das Signal um: aus 1 wird 0, aus 0 wird 1. "
        "Der Kreis am Ausgang heißt: umgekehrt."
    },

    // --- Neu: weitere Halbleiter -------------------------
    {
        "Schottky-Diode", Symbol::Schottky,
        "D", "-",
        "UF = ca. 0,3 V",
        "Diode mit kleiner Durchlassspannung und sehr schnellem "
        "Schalten. Gut für Netzteile und Verpolschutz."
    },
    {
        "Kapazitätsdiode", Symbol::Kapazitaetsdiode,
        "C", "Farad (F)",
        "mehr U: C kleiner",
        "Wird in Sperrrichtung betrieben. Je höher die Spannung, "
        "desto kleiner ihre Kapazität. Stimmt z. B. Radios ab."
    },
    {
        "Gleichrichter", Symbol::Brueckengleichrichter,
        "V", "-",
        "Us = U · √2 - 1,4 V",
        "Brücke aus vier Dioden: macht aus Wechselspannung "
        "Gleichspannung. Es leiten immer zwei Dioden (1,4 V)."
    },
    {
        "DIAC", Symbol::DIAC,
        "V", "-",
        "U > ca. 30 V: an",
        "Leitet in beide Richtungen, aber erst ab der "
        "Kippspannung. Gibt dem Triac im Dimmer den Zündimpuls."
    },
    {
        "IGBT", Symbol::IGBT,
        "T", "-",
        "UGE > Uth: an",
        "Gate wie beim MOSFET, Ausgang wie beim Transistor. "
        "Schaltet große Ströme und Spannungen, z. B. im E-Auto."
    },
    {
        "P-MOSFET", Symbol::PMOSFET,
        "T", "-",
        "UGS < -Uth: an",
        "P-Kanal: Source an Plus. Leitet, wenn das Gate deutlich "
        "negativer ist als die Source. Schaltet auf der Plus-Seite."
    },
    {
        "JFET", Symbol::JFET,
        "T", "-",
        "UGS = 0 V: leitet",
        "Sperrschicht-FET: leitet schon ohne Gatespannung. "
        "Minus am Gate sperrt ihn (hier N-Kanal)."
    },
    {
        "Darlington", Symbol::Darlington,
        "T", "-",
        "B = B1 · B2",
        "Zwei Transistoren hintereinander: Die Verstärkungen "
        "werden malgenommen. UBE ist dafür ca. 1,4 V."
    },

    // --- Neu: Schalter und Kontakte ----------------------
    {
        "Öffner", Symbol::Oeffner,
        "S", "-",
        "Ruhe: geschlossen",
        "Kontakt, der in Ruhe geschlossen ist. Betätigt man "
        "ihn, öffnet er den Kreis. Z. B. beim Not-Aus."
    },
    {
        "Wechsler", Symbol::Wechsler,
        "S", "-",
        "1 Eingang, 2 Wege",
        "Umschalter: verbindet den Kontakt links entweder mit "
        "dem oberen oder dem unteren Weg. Z. B. im Relais."
    },
    {
        "Reedkontakt", Symbol::Reedkontakt,
        "S", "-",
        "Magnet nah: zu",
        "Zwei Metallzungen im Glasröhrchen. Ein Magnet in der "
        "Nähe schließt sie. Z. B. als Fensterkontakt."
    },

    // --- Neu: einstellbare und passive Bauteile ----------
    {
        "Drehkondensator", Symbol::Drehkondensator,
        "C", "Farad (F)",
        "mehr Fläche: C größer",
        "Einstellbarer Kondensator: Beim Drehen ändert sich, "
        "wie weit sich die Platten überdecken. Z. B. im Radio."
    },
    {
        "Trimmpoti", Symbol::Trimmpoti,
        "R", "Ohm (Ω)",
        "U2 = U * R2 / R",
        "Kleines Poti auf der Platine. Es wird nur einmal mit "
        "dem Schraubendreher eingestellt, z. B. zum Abgleich."
    },
    {
        "Spule mit Kern", Symbol::SpuleMitKern,
        "L", "Henry (H)",
        "Kern: L viel größer",
        "Ein Eisen- oder Ferritkern verstärkt das Magnetfeld. "
        "Als Drossel dämpft sie Störungen im Netzteil."
    },
    {
        "Ferritperle", Symbol::Ferritperle,
        "L", "Ohm (Ω)",
        "hohe f: Z groß",
        "Ferritring um eine Leitung. Bei hohen Frequenzen "
        "bremst er wie ein Widerstand und filtert Störungen."
    },
    {
        "Shunt", Symbol::Shunt,
        "R", "Ohm (Ω)",
        "I = U / R",
        "Sehr kleiner, genauer Widerstand zum Strommessen. Man "
        "misst die kleine Spannung daran und rechnet I aus."
    },
    {
        "Thermoelement", Symbol::Thermoelement,
        "U", "Volt (V)",
        "mehr ΔT: mehr U",
        "Zwei verschiedene Metalle sind verbunden. Wird die "
        "Stelle warm, entsteht eine kleine Spannung (mV)."
    },

    // --- Neu: Quellen, Anzeigen, Messgeräte --------------
    {
        "Akku", Symbol::Akku,
        "U", "Volt (V)",
        "t = Q / I",
        "Wiederaufladbare Batterie aus mehreren Zellen. Li-Ion: "
        "3,7 V pro Zelle. Die Ladung Q steht in mAh drauf."
    },
    {
        "Glimmlampe", Symbol::Glimmlampe,
        "H", "-",
        "U hoch: Gas leuchtet",
        "Glaskolben mit Neongas und zwei Elektroden. Ab etwa "
        "60 bis 90 V leuchtet das Gas orange. Z. B. im Prüfer."
    },
    {
        "Wattmeter", Symbol::Wattmeter,
        "P", "Watt (W)",
        "P = U · I",
        "Misst die Leistung. Dazu misst es gleichzeitig den "
        "Strom (in Reihe) und die Spannung (parallel)."
    },
    {
        "Ohmmeter", Symbol::Ohmmeter,
        "R", "Ohm (Ω)",
        "R = U / I",
        "Misst den Widerstand mit einem eigenen kleinen Strom. "
        "Nur messen, wenn die Schaltung spannungsfrei ist!"
    },

    // --- Neu: Digitaltechnik -----------------------------
    {
        "NAND-Gatter", Symbol::NAND,
        "&", "-",
        "Y = nicht (A · B)",
        "UND mit umgekehrtem Ausgang: Y ist nur 0, wenn alle "
        "Eingänge 1 sind. Aus NAND kann man jedes Gatter bauen."
    },
    {
        "NOR-Gatter", Symbol::NOR,
        "≥1", "-",
        "Y = nicht (A + B)",
        "ODER mit umgekehrtem Ausgang: Y ist nur 1, wenn alle "
        "Eingänge 0 sind."
    },
    {
        "XOR-Gatter", Symbol::XOR,
        "=1", "-",
        "Y = A ⊕ B",
        "Exklusiv-ODER: Y ist 1, wenn die Eingänge verschieden "
        "sind. Sind beide gleich, ist Y 0."
    },
    {
        "XNOR-Gatter", Symbol::XNOR,
        "=1", "-",
        "Y = nicht (A ⊕ B)",
        "Gegenteil von XOR: Y ist 1, wenn beide Eingänge gleich "
        "sind. Damit vergleicht man zwei Bits."
    },
    {
        "Schmitt-Trigger", Symbol::SchmittTrigger,
        "-", "-",
        "2 Schaltschwellen",
        "Schaltet erst über der oberen Schwelle ein und erst "
        "unter der unteren aus. Macht wackelige Signale sauber."
    },
    {
        "NE555 (Timer)", Symbol::NE555,
        "IC", "-",
        "t = 1,1 · R · C",
        "Timer-Baustein: erzeugt einen Takt (Blinker) oder "
        "einen Impuls mit fester Dauer. Die Zeit legen R und C fest."
    },
};

static constexpr int ANZAHL = ANZAHL_VON(BAUTEILE);


// ------------------------------------------------------------
//
// Die Zeichenfläche ist 120 x 60 Punkte groß, die Leitung
// verläuft in der Mitte (y = 30). Alle Zeichen nach
// DIN EN 60617.
//
// Die Punkte stehen hier in Punkten. linie() rechnet sie beim
// Zeichnen in Pixel um (beim Waveshare mal 2).

// Anzahl der Punkte in einem Array
#define PUNKTE(arr) (sizeof(arr) / sizeof(arr[0]))

// Gemeinsame Anschlussleitungen
static const lv_point_precise_t WIRE_L_30[] = { {  0, 30 }, {  30, 30 } };
static const lv_point_precise_t WIRE_R_90[] = { { 90, 30 }, { 120, 30 } };
static const lv_point_precise_t WIRE_L_40[] = { {  0, 30 }, {  40, 30 } };
static const lv_point_precise_t WIRE_R_80[] = { { 80, 30 }, { 120, 30 } };
static const lv_point_precise_t WIRE_L_44[] = { {  0, 30 }, {  44, 30 } };
static const lv_point_precise_t WIRE_R_68[] = { { 68, 30 }, { 120, 30 } };
static const lv_point_precise_t WIRE_FULL[] = { {  0, 30 }, { 120, 30 } };

// Potentiometer: Schleifer-Pfeil von oben
static const lv_point_precise_t POTI_STIEL[] = { { 60, 0 }, { 60, 16 } };
static const lv_point_precise_t POTI_SPITZE[] = { { 55, 10 }, { 60, 16 }, { 65, 10 } };

// Kondensator
static const lv_point_precise_t C_WIRE_LEFT[]   = { {  0, 30 }, {  52, 30 } };
static const lv_point_precise_t C_PLATE_LEFT[]  = { { 52,  8 }, {  52, 52 } };
static const lv_point_precise_t C_PLATE_RIGHT[] = { { 68,  8 }, {  68, 52 } };
static const lv_point_precise_t C_WIRE_RIGHT[]  = { { 68, 30 }, { 120, 30 } };

// Spule: wird beim ersten Gebrauch berechnet (4 Halbkreise)
static lv_point_precise_t SPULE_BOEGEN[4 * 9];
static const lv_point_precise_t SPULE_WIRE_L[] = { {  0, 30 }, {  24, 30 } };
static const lv_point_precise_t SPULE_WIRE_R[] = { { 96, 30 }, { 120, 30 } };

// Diode: Dreieck zeigt in Durchlassrichtung, Strich = Kathode
static const lv_point_precise_t DIODE_DREIECK[] = { { 44, 16 }, { 44, 44 }, { 68, 30 }, { 44, 16 } };
static const lv_point_precise_t DIODE_STRICH[]  = { { 68, 16 }, { 68, 44 } };

// LED: zwei Pfeile für das ausgestrahlte Licht
static const lv_point_precise_t LED_PFEIL1[]  = { { 64, 16 }, { 74,  6 } };
static const lv_point_precise_t LED_SPITZE1[] = { { 68,  7 }, { 74,  6 }, { 73, 12 } };
static const lv_point_precise_t LED_PFEIL2[]  = { { 72, 18 }, { 82,  8 } };
static const lv_point_precise_t LED_SPITZE2[] = { { 76,  9 }, { 82,  8 }, { 81, 14 } };

// Transistor (NPN): Basis links, Kollektor oben, Emitter unten
static const lv_point_precise_t T_BASIS[]     = { {  0, 30 }, { 48, 30 } };
static const lv_point_precise_t T_BALKEN[]    = { { 48, 12 }, { 48, 48 } };
static const lv_point_precise_t T_KOLLEKTOR[] = { { 48, 22 }, { 72,  8 }, { 72, 0 } };
static const lv_point_precise_t T_EMITTER[]   = { { 48, 38 }, { 72, 52 }, { 72, 60 } };
static const lv_point_precise_t T_PFEIL[]     = { { 61, 50 }, { 70, 51 }, { 65, 43 } };

// Lampe: Kreis mit Kreuz
static const lv_point_precise_t LAMPE_WIRE_L[] = { {  0, 30 }, {  42, 30 } };
static const lv_point_precise_t LAMPE_WIRE_R[] = { { 78, 30 }, { 120, 30 } };
static const lv_point_precise_t LAMPE_X1[]     = { { 47, 17 }, { 73, 43 } };
static const lv_point_precise_t LAMPE_X2[]     = { { 47, 43 }, { 73, 17 } };

// Batterie: langer Strich = Plus, kurzer dicker Strich = Minus
static const lv_point_precise_t BAT_WIRE_L[] = { {  0, 30 }, {  52, 30 } };
static const lv_point_precise_t BAT_PLUS[]   = { { 52, 10 }, {  52, 50 } };
static const lv_point_precise_t BAT_MINUS[]  = { { 64, 20 }, {  64, 40 } };
static const lv_point_precise_t BAT_WIRE_R[] = { { 64, 30 }, { 120, 30 } };

// Schalter (Schliesser), im Ruhezustand offen
static const lv_point_precise_t SCHALTER_HEBEL[] = { { 40, 30 }, { 76, 12 } };

// NTC / PTC: Schräger Strich durch den Widerstand mit Knick
static const lv_point_precise_t THERMO_STRICH[] = { { 14, 52 }, { 26, 52 }, { 96, 8 } };

// LDR: zwei Pfeile, die auf den Widerstand zeigen (Licht fällt ein)
static const lv_point_precise_t LDR_PFEIL1[]  = { { 36,  0 }, { 48, 14 } };
static const lv_point_precise_t LDR_SPITZE1[] = { { 42, 11 }, { 48, 14 }, { 46,  7 } };
static const lv_point_precise_t LDR_PFEIL2[]  = { { 50,  0 }, { 62, 14 } };
static const lv_point_precise_t LDR_SPITZE2[] = { { 56, 11 }, { 62, 14 }, { 60,  7 } };

// Elko: Plus-Platte als Rechteck, Minus-Platte gefüllt
static const lv_point_precise_t ELKO_WIRE_L[] = { {  0, 30 }, {  48, 30 } };
static const lv_point_precise_t ELKO_MINUS[]  = { { 68,  8 }, {  68, 52 } };

// Z-Diode: Kathodenstrich mit abgeknickten Enden
static const lv_point_precise_t ZDIODE_STRICH[] = { { 63, 12 }, { 68, 16 }, { 68, 44 }, { 73, 48 } };

// Freilaufdiode: Spule oben, Diode (Strich links = Plus) unten
static lv_point_precise_t FREILAUF_BOEGEN[4 * 9];
static const lv_point_precise_t FL_WIRE_L[]   = { {   0, 30 }, {  16, 30 } };
static const lv_point_precise_t FL_WIRE_R[]   = { { 104, 30 }, { 120, 30 } };
static const lv_point_precise_t FL_LINKS[]    = { {  16, 14 }, {  16, 46 } };
static const lv_point_precise_t FL_RECHTS[]   = { { 104, 14 }, { 104, 46 } };
static const lv_point_precise_t FL_OBEN_L[]   = { {  16, 14 }, {  36, 14 } };
static const lv_point_precise_t FL_OBEN_R[]   = { {  84, 14 }, { 104, 14 } };
static const lv_point_precise_t FL_UNTEN_L[]  = { {  16, 46 }, {  52, 46 } };
static const lv_point_precise_t FL_UNTEN_R[]  = { {  68, 46 }, { 104, 46 } };
static const lv_point_precise_t FL_DREIECK[]  = { {  68, 37 }, {  68, 55 }, { 52, 46 }, { 68, 37 } };
static const lv_point_precise_t FL_STRICH[]   = { {  52, 37 }, {  52, 55 } };

// PNP: Emitter oben, Pfeil zeigt zur Basis hin
static const lv_point_precise_t PNP_EMITTER[]   = { { 48, 22 }, { 72,  8 }, { 72,  0 } };
static const lv_point_precise_t PNP_PFEIL[]     = { { 64, 17 }, { 55, 18 }, { 60, 10 } };
static const lv_point_precise_t PNP_KOLLEKTOR[] = { { 48, 38 }, { 72, 52 }, { 72, 60 } };

// Wechselspannungsquelle: Sinuskurve im Kreis (wird berechnet)
static lv_point_precise_t SINUS[13];

// Taster: Hebel wie beim Schalter, dazu der Druckknopf
static const lv_point_precise_t TASTER_STOESSEL[] = { { 58, 21 }, { 58,  4 } };
static const lv_point_precise_t TASTER_KNOPF[]    = { { 50,  4 }, { 66,  4 } };

// Relais: Spule links (eigener Steuerkreis), Kontakt rechts
static const lv_point_precise_t REL_SPULE_O[]  = { { 15,  0 }, {  15, 16 } };
static const lv_point_precise_t REL_SPULE_U[]  = { { 15, 44 }, {  15, 60 } };
static const lv_point_precise_t REL_WIRKLINIE[]= { { 26, 30 }, {  83, 38 } };
static const lv_point_precise_t REL_WIRE_L[]   = { { 50, 46 }, {  66, 46 } };
static const lv_point_precise_t REL_HEBEL[]    = { { 66, 46 }, { 100, 30 } };
static const lv_point_precise_t REL_WIRE_R[]   = { { 102, 46 }, { 120, 46 } };

// Transformator: zwei sich überlappende Kreise
static const lv_point_precise_t TRAFO_WIRE_L[] = { {  0, 30 }, {  36, 30 } };
static const lv_point_precise_t TRAFO_WIRE_R[] = { { 84, 30 }, { 120, 30 } };

// Lautsprecher: Rechteck mit Trichter (Membran)
static const lv_point_precise_t LS_WIRE_O[]   = { {  0, 24 }, { 42, 24 } };
static const lv_point_precise_t LS_WIRE_U[]   = { {  0, 36 }, { 42, 36 } };
static const lv_point_precise_t LS_TRICHTER[] = { { 52, 18 }, { 68,  4 }, { 68, 56 }, { 52, 42 } };

// Masse / Erde: senkrechter Strich und drei kürzer werdende Striche
static const lv_point_precise_t MASSE_STIEL[] = { { 60,  0 }, { 60, 30 } };
static const lv_point_precise_t MASSE_1[]     = { { 40, 30 }, { 80, 30 } };
static const lv_point_precise_t MASSE_2[]     = { { 47, 39 }, { 73, 39 } };
static const lv_point_precise_t MASSE_3[]     = { { 54, 48 }, { 66, 48 } };


// --- Neue Schaltzeichen ---------------------------------------

// Varistor: Widerstand mit schrägem Strich, unten mit Knick
static const lv_point_precise_t VARISTOR_STRICH[] = { { 14, 52 }, { 26, 52 }, { 96, 8 } };

// Quarz: zwei Platten, dazwischen ein Rechteck
static const lv_point_precise_t Q_WIRE_L[]  = { {  0, 30 }, {  44, 30 } };
static const lv_point_precise_t Q_PLATTE_L[] = { { 44, 14 }, { 44, 46 } };
static const lv_point_precise_t Q_PLATTE_R[] = { { 76, 14 }, { 76, 46 } };
static const lv_point_precise_t Q_WIRE_R[]  = { { 76, 30 }, { 120, 30 } };

// MOSFET (N-Kanal, selbstsperrend): Gate links, Kanal in drei Stücken
static const lv_point_precise_t M_GATE_WIRE[] = { {  0, 30 }, { 40, 30 } };
static const lv_point_precise_t M_GATE[]      = { { 40, 14 }, { 40, 46 } };
static const lv_point_precise_t M_KANAL1[]    = { { 48, 10 }, { 48, 20 } };
static const lv_point_precise_t M_KANAL2[]    = { { 48, 25 }, { 48, 35 } };
static const lv_point_precise_t M_KANAL3[]    = { { 48, 40 }, { 48, 50 } };
static const lv_point_precise_t M_DRAIN[]     = { { 48, 15 }, { 72, 15 }, { 72, 0 } };
static const lv_point_precise_t M_SOURCE[]    = { { 48, 45 }, { 72, 45 }, { 72, 60 } };
static const lv_point_precise_t M_MITTE[]     = { { 50, 30 }, { 72, 30 }, { 72, 45 } };
static const lv_point_precise_t M_PFEIL[]     = { { 57, 25 }, { 51, 30 }, { 57, 35 } };

// Thyristor: Diode mit Gate an der Kathode
static const lv_point_precise_t THY_GATE[] = { { 66, 40 }, { 80, 54 }, { 80, 60 } };

// Triac: zwei Dreiecke gegeneinander zwischen zwei Balken
static const lv_point_precise_t TRIAC_WIRE_L[] = { {  0, 30 }, {  50, 30 } };
static const lv_point_precise_t TRIAC_WIRE_R[] = { { 70, 30 }, { 120, 30 } };
static const lv_point_precise_t TRIAC_BALKEN_L[] = { { 50, 10 }, { 50, 50 } };
static const lv_point_precise_t TRIAC_BALKEN_R[] = { { 70, 10 }, { 70, 50 } };
static const lv_point_precise_t TRIAC_OBEN[]   = { { 50, 12 }, { 50, 28 }, { 70, 20 }, { 50, 12 } };
static const lv_point_precise_t TRIAC_UNTEN[]  = { { 70, 32 }, { 70, 48 }, { 50, 40 }, { 70, 32 } };
static const lv_point_precise_t TRIAC_GATE[]   = { { 52, 48 }, { 40, 58 } };

// Optokoppler: LED links (senkrecht), Fototransistor rechts
static const lv_point_precise_t OK_LED_OBEN[]   = { { 26,  0 }, { 26, 20 } };
static const lv_point_precise_t OK_LED_DREIECK[] = { { 18, 20 }, { 34, 20 }, { 26, 34 }, { 18, 20 } };
static const lv_point_precise_t OK_LED_STRICH[] = { { 18, 34 }, { 34, 34 } };
static const lv_point_precise_t OK_LED_UNTEN[]  = { { 26, 34 }, { 26, 60 } };
static const lv_point_precise_t OK_BALKEN[]     = { { 74, 14 }, { 74, 46 } };
static const lv_point_precise_t OK_KOLLEKTOR[]  = { { 74, 22 }, { 94, 10 }, { 94, 0 } };
static const lv_point_precise_t OK_EMITTER[]    = { { 74, 38 }, { 94, 50 }, { 94, 60 } };
static const lv_point_precise_t OK_PFEIL[]      = { { 86, 49 }, { 92, 49 }, { 89, 44 } };

// OPV: Dreieck mit zwei Eingängen
static const lv_point_precise_t OPV_DREIECK[] = { { 34, 2 }, { 34, 58 }, { 94, 30 }, { 34, 2 } };
static const lv_point_precise_t OPV_MINUS[]   = { {  0, 16 }, { 34, 16 } };
static const lv_point_precise_t OPV_PLUS[]    = { {  0, 44 }, { 34, 44 } };
static const lv_point_precise_t OPV_AUSGANG[] = { { 94, 30 }, { 120, 30 } };

// Spannungsregler: Kasten mit Eingang, Ausgang und Masse
static const lv_point_precise_t REG_EIN[]  = { {  0, 22 }, {  38, 22 } };
static const lv_point_precise_t REG_AUS[]  = { { 82, 22 }, { 120, 22 } };
static const lv_point_precise_t REG_GND[]  = { { 60, 40 }, {  60, 60 } };

// Mikrofon: Kreis mit Strich an der Seite
static const lv_point_precise_t MIK_WIRE_L[] = { {  0, 30 }, {  44, 30 } };
static const lv_point_precise_t MIK_STRICH[] = { { 44, 14 }, {  44, 46 } };
static const lv_point_precise_t MIK_WIRE_R[] = { { 76, 30 }, { 120, 30 } };

// Summer: Halbkreis auf einem Strich, Anschlüsse nach unten
static const lv_point_precise_t SUMMER_BODEN[] = { { 40, 40 }, { 80, 40 } };
static const lv_point_precise_t SUMMER_BEIN1[] = { { 50, 40 }, { 50, 60 } };
static const lv_point_precise_t SUMMER_BEIN2[] = { { 70, 40 }, { 70, 60 } };

// Antenne: Mast mit V oben
static const lv_point_precise_t ANT_MAST[] = { { 60, 60 }, { 60, 6 } };
static const lv_point_precise_t ANT_V[]    = { { 42,  2 }, { 60, 22 }, { 78, 2 } };

// Logikgatter: Kasten mit Eingängen links, Ausgang rechts
static const lv_point_precise_t GATTER_A[]   = { {  0, 18 }, { 40, 18 } };
static const lv_point_precise_t GATTER_B[]   = { {  0, 42 }, { 40, 42 } };
static const lv_point_precise_t GATTER_EIN[] = { {  0, 30 }, { 40, 30 } };
static const lv_point_precise_t GATTER_Y[]   = { { 80, 30 }, { 120, 30 } };
static const lv_point_precise_t NICHT_Y[]    = { { 88, 30 }, { 120, 30 } };


// ------------------------------------------------------------
// Zeichenfunktionen
// ------------------------------------------------------------
//
// Kurze Namen für die Funktionen aus zeichnen.cpp, mit der
// Strichstärke für die großen Schaltzeichen (3 statt 2)

static void add_line(lv_obj_t *f, const lv_point_precise_t *punkte,
                     int anzahl, int breite = 3)
{
    linie(f, punkte, anzahl, breite);
}

// Rechteck ohne Füllung (Widerstand, Sicherung)
static void add_rect(lv_obj_t *f, int x, int y, int w, int h)
{
    rechteck(f, x, y, w, h, 3);
}

// Gestrichelte Linie (mechanische Verbindung bei Relais und Taster)
static void add_dashed_line(lv_obj_t *f, const lv_point_precise_t *p)
{
    gestrichelt(f, Punkt{ (int16_t)p[0].x, (int16_t)p[0].y },
                   Punkt{ (int16_t)p[1].x, (int16_t)p[1].y });
}

// Kleine Beschriftung im Schaltzeichen, z. B. "+" oder "-t°"
static void add_small_text(lv_obj_t *f, const char *text, int x, int y)
{
    beschriftung(f, text, x, y);
}

// Kreis um den Mittelpunkt (cx, 30), optional mit Buchstabe
// (M = Motor, G = Generator, V = Voltmeter, A = Amperemeter)
static void add_circle(lv_obj_t *f, int radius, const char *letter, int cx = 60)
{
    kreis(f, cx, 30, radius, letter, 3);
}


static const float PI_F = 3.14159265f;

// Berechnet 4 Halbkreise (Spule) ab x_start auf Höhe y.
// Jeder Bogen besteht aus 9 Punkten.
static void berechne_boegen(lv_point_precise_t *punkte, float x_start, float y, float radius)
{
    int i = 0;
    for (int bogen = 0; bogen < 4; bogen++)
    {
        float mitte_x = x_start + radius + 2 * radius * bogen;
        for (int schritt = 0; schritt <= 8; schritt++)
        {
            float winkel = PI_F * schritt / 8;
            punkte[i].x = (lv_value_precise_t)(mitte_x - radius * cosf(winkel));
            punkte[i].y = (lv_value_precise_t)(y - radius * sinf(winkel));
            i++;
        }
    }
}


// Alle berechneten Punkte einmalig beim ersten Gebrauch anlegen
static void berechne_kurven()
{
    static bool fertig = false;
    if (fertig) return;

    berechne_boegen(SPULE_BOEGEN, 24, 30, 9);      // Spule: 72 Punkte breit
    berechne_boegen(FREILAUF_BOEGEN, 36, 14, 6);   // kleine Spule oben

    // Eine volle Sinus-Schwingung von x = 48 bis 72
    for (int i = 0; i < 13; i++)
    {
        SINUS[i].x = (lv_value_precise_t)(48 + 2 * i);
        SINUS[i].y = (lv_value_precise_t)(30 - 7 * sinf(2 * PI_F * i / 12));
    }
    fertig = true;
}



// --- Neue Schaltzeichen (mit den Funktionen aus zeichnen.h) ----

// Logikgatter mit zwei Eingängen: Kasten mit Zeichen, bei
// "umgekehrt" mit Kreis am Ausgang
static void gatter_zwei(lv_obj_t *f, const char *zeichen, bool umgekehrt)
{
    add_line(f, GATTER_A, PUNKTE(GATTER_A));
    add_line(f, GATTER_B, PUNKTE(GATTER_B));
    add_rect(f, 40, 4, 40, 52);
    if (umgekehrt)
    {
        kreis(f, 84, 30, 4, nullptr, 2);
        add_line(f, NICHT_Y, PUNKTE(NICHT_Y));
    }
    else
    {
        add_line(f, GATTER_Y, PUNKTE(GATTER_Y));
    }
    add_small_text(f, zeichen, 50, 6);
    add_small_text(f, "A", 2, 0);
    add_small_text(f, "B", 2, 42);
    add_small_text(f, "Y", 108, 10);
}

// Diode wie oben, aber ohne Kathodenstrich und rechte Leitung
static void diode_dreieck(lv_obj_t *f)
{
    add_line(f, WIRE_L_44, PUNKTE(WIRE_L_44));
    add_line(f, DIODE_DREIECK, PUNKTE(DIODE_DREIECK));
}

static void neue_symbole(lv_obj_t *f, Symbol symbol)
{
    switch (symbol)
    {
        // Schottky: Kathodenstrich mit zwei Haken (wie ein S)
        case Symbol::Schottky:
            diode_dreieck(f);
            linie(f, { { 74, 21 }, { 74, 16 }, { 68, 16 }, { 68, 44 },
                       { 62, 44 }, { 62, 39 } }, 3);
            add_line(f, WIRE_R_68, PUNKTE(WIRE_R_68));
            break;

        // Kapazitätsdiode: Diode mit zweiter Platte (Kondensator)
        case Symbol::Kapazitaetsdiode:
            diode_dreieck(f);
            add_line(f, DIODE_STRICH, PUNKTE(DIODE_STRICH));
            linie(f, { { 77, 16 }, { 77, 44 } }, 3);
            linie(f, { { 77, 30 }, { 120, 30 } }, 3);
            break;

        // Brückengleichrichter: Raute mit Diode, ~ links und
        // rechts, + oben, - unten
        case Symbol::Brueckengleichrichter:
            linie(f, { { 0, 30 }, { 34, 30 } }, 3);
            linie(f, { { 86, 30 }, { 120, 30 } }, 3);
            linie(f, { { 60, 4 }, { 86, 30 }, { 60, 56 }, { 34, 30 }, { 60, 4 } }, 3);
            linie(f, { { 60, 0 }, { 60, 4 } }, 3);
            linie(f, { { 60, 56 }, { 60, 60 } }, 3);
            linie(f, { { 52, 21 }, { 52, 39 }, { 67, 30 }, { 52, 21 } }, 2);
            linie(f, { { 67, 21 }, { 67, 39 } }, 2);
            add_small_text(f, "~", 8, 8);
            add_small_text(f, "~", 104, 8);
            add_small_text(f, "+", 67, 0);
            add_small_text(f, "-", 68, 42);
            break;

        // DIAC: wie der Triac, aber ohne Gate
        case Symbol::DIAC:
            add_line(f, TRIAC_WIRE_L, PUNKTE(TRIAC_WIRE_L));
            add_line(f, TRIAC_WIRE_R, PUNKTE(TRIAC_WIRE_R));
            add_line(f, TRIAC_BALKEN_L, PUNKTE(TRIAC_BALKEN_L));
            add_line(f, TRIAC_BALKEN_R, PUNKTE(TRIAC_BALKEN_R));
            add_line(f, TRIAC_OBEN, PUNKTE(TRIAC_OBEN), 2);
            add_line(f, TRIAC_UNTEN, PUNKTE(TRIAC_UNTEN), 2);
            break;

        // IGBT: Gate isoliert (eigene Platte), dahinter wie ein
        // Transistor mit Pfeil am Emitter
        case Symbol::IGBT:
            linie(f, { { 0, 30 }, { 40, 30 } }, 3);
            linie(f, { { 40, 14 }, { 40, 46 } }, 3);
            add_line(f, T_BALKEN, PUNKTE(T_BALKEN), 4);
            add_line(f, T_KOLLEKTOR, PUNKTE(T_KOLLEKTOR));
            add_line(f, T_EMITTER, PUNKTE(T_EMITTER));
            add_line(f, T_PFEIL, PUNKTE(T_PFEIL));
            add_small_text(f, "G", 6, 6);
            add_small_text(f, "C", 80, 0);
            add_small_text(f, "E", 80, 42);
            break;

        // P-Kanal-MOSFET: Pfeil zeigt vom Kanal weg, Source oben
        case Symbol::PMOSFET:
            add_line(f, M_GATE_WIRE, PUNKTE(M_GATE_WIRE));
            add_line(f, M_GATE, PUNKTE(M_GATE));
            add_line(f, M_KANAL1, PUNKTE(M_KANAL1), 4);
            add_line(f, M_KANAL2, PUNKTE(M_KANAL2), 4);
            add_line(f, M_KANAL3, PUNKTE(M_KANAL3), 4);
            add_line(f, M_DRAIN, PUNKTE(M_DRAIN));
            add_line(f, M_SOURCE, PUNKTE(M_SOURCE));
            linie(f, { { 50, 30 }, { 72, 30 }, { 72, 15 } }, 3);
            linie(f, { { 57, 25 }, { 64, 30 }, { 57, 35 } }, 2);
            add_small_text(f, "G", 6, 6);
            add_small_text(f, "S", 80, 0);
            add_small_text(f, "D", 80, 42);
            break;

        // JFET (N-Kanal): durchgehender Kanal, Gate mit Pfeil
        // zum Kanal hin
        case Symbol::JFET:
            linie(f, { { 0, 30 }, { 46, 30 } }, 3);
            linie(f, { { 38, 24 }, { 46, 30 }, { 38, 36 } }, 2);
            linie(f, { { 48, 8 }, { 48, 52 } }, 4);
            linie(f, { { 48, 16 }, { 72, 16 }, { 72, 0 } }, 3);
            linie(f, { { 48, 44 }, { 72, 44 }, { 72, 60 } }, 3);
            add_small_text(f, "G", 6, 6);
            add_small_text(f, "D", 80, 0);
            add_small_text(f, "S", 80, 42);
            break;

        // Darlington: Emitter von T1 steuert die Basis von T2,
        // die Kollektoren sind verbunden
        case Symbol::Darlington:
            linie(f, { { 0, 20 }, { 20, 20 } }, 2);
            bt_npn(f, 40, 20, nullptr);
            bt_npn(f, 80, 40, nullptr);
            linie(f, { { 50, 40 }, { 60, 40 } }, 2);
            linie(f, { { 50, 4 }, { 90, 4 }, { 90, 20 } }, 2);
            linie(f, { { 90, 4 }, { 120, 4 } }, 2);
            punkt(f, 90, 4);
            add_small_text(f, "B", 2, 24);
            add_small_text(f, "C", 108, 8);
            add_small_text(f, "E", 100, 42);
            break;

        // Öffner: der Hebel liegt in Ruhe am Gegenkontakt an
        case Symbol::Oeffner:
            add_line(f, WIRE_L_40, PUNKTE(WIRE_L_40));
            linie(f, { { 40, 30 }, { 84, 12 } }, 3);
            linie(f, { { 78, 13 }, { 78, 30 }, { 120, 30 } }, 3);
            break;

        // Wechsler: Hebel liegt oben an, unten ist offen
        case Symbol::Wechsler:
            add_line(f, WIRE_L_40, PUNKTE(WIRE_L_40));
            linie(f, { { 40, 30 }, { 86, 16 } }, 3);
            linie(f, { { 78, 19 }, { 78, 10 }, { 120, 10 } }, 3);
            linie(f, { { 80, 46 }, { 120, 46 } }, 3);
            break;

        // Reedkontakt: Schliesser im Glasröhrchen
        case Symbol::Reedkontakt:
            linie(f, { { 0, 30 }, { 42, 30 } }, 3);
            linie(f, { { 42, 30 }, { 74, 16 } }, 3);
            linie(f, { { 78, 30 }, { 120, 30 } }, 3);
            rechteck(f, 28, 8, 64, 38, 2);
            break;

        // Drehkondensator: Kondensator mit schrägem Pfeil
        case Symbol::Drehkondensator:
            add_line(f, C_WIRE_LEFT, PUNKTE(C_WIRE_LEFT));
            add_line(f, C_PLATE_LEFT, PUNKTE(C_PLATE_LEFT));
            add_line(f, C_PLATE_RIGHT, PUNKTE(C_PLATE_RIGHT));
            add_line(f, C_WIRE_RIGHT, PUNKTE(C_WIRE_RIGHT));
            pfeil(f, Punkt{ 36, 56 }, Punkt{ 84, 4 });
            break;

        // Trimmpoti: Schleifer mit Querstrich statt Pfeil
        // (wird mit Werkzeug eingestellt)
        case Symbol::Trimmpoti:
            add_line(f, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(f, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(f, 30, 18, 60, 24);
            linie(f, { { 60, 0 }, { 60, 14 } }, 3);
            linie(f, { { 51, 14 }, { 69, 14 } }, 3);
            break;

        // Spule mit Kern: Strich über den Wicklungen
        case Symbol::SpuleMitKern:
            add_line(f, SPULE_WIRE_L, PUNKTE(SPULE_WIRE_L));
            add_line(f, SPULE_BOEGEN, PUNKTE(SPULE_BOEGEN));
            add_line(f, SPULE_WIRE_R, PUNKTE(SPULE_WIRE_R));
            linie(f, { { 24, 12 }, { 96, 12 } }, 3);
            break;

        // Ferritperle: dicker schräger Block auf der Leitung
        case Symbol::Ferritperle:
            add_line(f, WIRE_FULL, PUNKTE(WIRE_FULL));
            linie(f, { { 52, 46 }, { 68, 14 } }, 12);
            break;

        // Shunt: Widerstand mit zwei Messanschlüssen oben
        case Symbol::Shunt:
            add_line(f, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(f, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(f, 30, 18, 60, 24);
            linie(f, { { 40, 2 }, { 40, 18 } }, 2);
            linie(f, { { 80, 2 }, { 80, 18 } }, 2);
            break;

        // Thermoelement: zwei Metalle, der dicke Schenkel ist Minus
        case Symbol::Thermoelement:
            linie(f, { { 14, 14 }, { 50, 14 }, { 84, 27 } }, 2);
            linie(f, { { 14, 40 }, { 50, 40 }, { 84, 27 } }, 5);
            punkt(f, 84, 27);
            add_small_text(f, "+", 0, 5);
            add_small_text(f, "-", 2, 31);
            add_small_text(f, "t°", 92, 20);
            break;

        // Akku: mehrere Zellen in Reihe (lang = Plus)
        case Symbol::Akku:
            linie(f, { { 0, 30 }, { 36, 30 } }, 3);
            linie(f, { { 36, 10 }, { 36, 50 } }, 3);
            linie(f, { { 46, 20 }, { 46, 40 } }, 7);
            gestrichelt(f, Punkt{ 52, 30 }, Punkt{ 68, 30 });
            linie(f, { { 74, 10 }, { 74, 50 } }, 3);
            linie(f, { { 84, 20 }, { 84, 40 } }, 7);
            linie(f, { { 84, 30 }, { 120, 30 } }, 3);
            add_small_text(f, "+", 20, 0);
            break;

        // Glimmlampe: Kreis mit zwei Elektroden und Punkt (Gas)
        case Symbol::Glimmlampe:
            linie(f, { { 0, 30 }, { 52, 30 } }, 3);
            linie(f, { { 68, 30 }, { 120, 30 } }, 3);
            add_circle(f, 18, nullptr);
            linie(f, { { 52, 20 }, { 52, 40 } }, 3);
            linie(f, { { 68, 20 }, { 68, 40 } }, 3);
            punkt(f, 60, 21);
            break;

        case Symbol::Wattmeter:
        case Symbol::Ohmmeter:
            add_line(f, WIRE_L_40, PUNKTE(WIRE_L_40));
            add_line(f, WIRE_R_80, PUNKTE(WIRE_R_80));
            add_circle(f, 20, symbol == Symbol::Wattmeter ? "W" : "Ω");
            break;

        case Symbol::NAND: gatter_zwei(f, "&", true);   break;
        case Symbol::NOR:  gatter_zwei(f, "≥1", true);  break;
        case Symbol::XOR:  gatter_zwei(f, "=1", false); break;
        case Symbol::XNOR: gatter_zwei(f, "=1", true);  break;

        // Schmitt-Trigger: Kasten mit Hysterese-Zeichen
        case Symbol::SchmittTrigger:
            add_line(f, GATTER_EIN, PUNKTE(GATTER_EIN));
            add_line(f, GATTER_Y, PUNKTE(GATTER_Y));
            add_rect(f, 40, 4, 40, 52);
            linie(f, { { 46, 40 }, { 64, 40 }, { 64, 20 } }, 2);
            linie(f, { { 56, 40 }, { 56, 20 }, { 74, 20 } }, 2);
            add_small_text(f, "A", 2, 10);
            add_small_text(f, "Y", 108, 10);
            break;

        // NE555: Baustein mit Eingängen links, Ausgang rechts
        case Symbol::NE555:
            linie(f, { { 0, 16 }, { 36, 16 } }, 3);
            linie(f, { { 0, 44 }, { 36, 44 } }, 3);
            linie(f, { { 84, 30 }, { 120, 30 } }, 3);
            add_rect(f, 36, 4, 48, 52);
            add_small_text(f, "555", 47, 20);
            break;

        default:
            break;
    }
}


static void draw_symbol(lv_obj_t *canvas, Symbol symbol)
{
    // Altes Schaltzeichen entfernen
    zeichnung_leeren(canvas);
    berechne_kurven();

    switch (symbol)
    {
        case Symbol::Widerstand:
            add_line(canvas, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(canvas, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(canvas, 30, 18, 60, 24);
            break;

        case Symbol::Potentiometer:
            add_line(canvas, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(canvas, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(canvas, 30, 18, 60, 24);
            add_line(canvas, POTI_STIEL, PUNKTE(POTI_STIEL));
            add_line(canvas, POTI_SPITZE, PUNKTE(POTI_SPITZE));
            break;

        case Symbol::Kondensator:
            add_line(canvas, C_WIRE_LEFT, PUNKTE(C_WIRE_LEFT));
            add_line(canvas, C_PLATE_LEFT, PUNKTE(C_PLATE_LEFT));
            add_line(canvas, C_PLATE_RIGHT, PUNKTE(C_PLATE_RIGHT));
            add_line(canvas, C_WIRE_RIGHT, PUNKTE(C_WIRE_RIGHT));
            break;

        case Symbol::Spule:
            add_line(canvas, SPULE_WIRE_L, PUNKTE(SPULE_WIRE_L));
            add_line(canvas, SPULE_BOEGEN, PUNKTE(SPULE_BOEGEN));
            add_line(canvas, SPULE_WIRE_R, PUNKTE(SPULE_WIRE_R));
            break;

        case Symbol::Diode:
        case Symbol::LED:
            add_line(canvas, WIRE_L_44, PUNKTE(WIRE_L_44));
            add_line(canvas, DIODE_DREIECK, PUNKTE(DIODE_DREIECK));
            add_line(canvas, DIODE_STRICH, PUNKTE(DIODE_STRICH));
            add_line(canvas, WIRE_R_68, PUNKTE(WIRE_R_68));
            if (symbol == Symbol::LED)
            {
                add_line(canvas, LED_PFEIL1, PUNKTE(LED_PFEIL1), 2);
                add_line(canvas, LED_SPITZE1, PUNKTE(LED_SPITZE1), 2);
                add_line(canvas, LED_PFEIL2, PUNKTE(LED_PFEIL2), 2);
                add_line(canvas, LED_SPITZE2, PUNKTE(LED_SPITZE2), 2);
            }
            break;

        case Symbol::Transistor:
            add_line(canvas, T_BASIS, PUNKTE(T_BASIS));
            add_line(canvas, T_BALKEN, PUNKTE(T_BALKEN), 5);
            add_line(canvas, T_KOLLEKTOR, PUNKTE(T_KOLLEKTOR));
            add_line(canvas, T_EMITTER, PUNKTE(T_EMITTER));
            add_line(canvas, T_PFEIL, PUNKTE(T_PFEIL));
            break;

        case Symbol::Lampe:
            add_line(canvas, LAMPE_WIRE_L, PUNKTE(LAMPE_WIRE_L));
            add_line(canvas, LAMPE_WIRE_R, PUNKTE(LAMPE_WIRE_R));
            add_circle(canvas, 18, nullptr);
            add_line(canvas, LAMPE_X1, PUNKTE(LAMPE_X1));
            add_line(canvas, LAMPE_X2, PUNKTE(LAMPE_X2));
            break;

        case Symbol::Batterie:
            add_line(canvas, BAT_WIRE_L, PUNKTE(BAT_WIRE_L));
            add_line(canvas, BAT_PLUS, PUNKTE(BAT_PLUS));
            add_line(canvas, BAT_MINUS, PUNKTE(BAT_MINUS), 7);
            add_line(canvas, BAT_WIRE_R, PUNKTE(BAT_WIRE_R));
            break;

        case Symbol::Schalter:
            add_line(canvas, WIRE_L_40, PUNKTE(WIRE_L_40));
            add_line(canvas, SCHALTER_HEBEL, PUNKTE(SCHALTER_HEBEL));
            add_line(canvas, WIRE_R_80, PUNKTE(WIRE_R_80));
            break;

        case Symbol::Sicherung:
            add_line(canvas, WIRE_FULL, PUNKTE(WIRE_FULL));
            add_rect(canvas, 38, 21, 44, 18);
            break;

        case Symbol::NTC:
        case Symbol::PTC:
            add_line(canvas, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(canvas, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(canvas, 30, 18, 60, 24);
            add_line(canvas, THERMO_STRICH, PUNKTE(THERMO_STRICH), 2);
            add_small_text(canvas, symbol == Symbol::NTC ? "-t°" : "+t°", 92, 40);
            break;

        case Symbol::LDR:
            add_line(canvas, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(canvas, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(canvas, 30, 18, 60, 24);
            add_line(canvas, LDR_PFEIL1, PUNKTE(LDR_PFEIL1), 2);
            add_line(canvas, LDR_SPITZE1, PUNKTE(LDR_SPITZE1), 2);
            add_line(canvas, LDR_PFEIL2, PUNKTE(LDR_PFEIL2), 2);
            add_line(canvas, LDR_SPITZE2, PUNKTE(LDR_SPITZE2), 2);
            break;

        case Symbol::Elko:
            add_line(canvas, ELKO_WIRE_L, PUNKTE(ELKO_WIRE_L));
            add_rect(canvas, 48, 8, 9, 44);
            add_line(canvas, ELKO_MINUS, PUNKTE(ELKO_MINUS), 6);
            add_line(canvas, C_WIRE_RIGHT, PUNKTE(C_WIRE_RIGHT));
            add_small_text(canvas, "+", 34, 0);
            break;

        case Symbol::ZDiode:
            add_line(canvas, WIRE_L_44, PUNKTE(WIRE_L_44));
            add_line(canvas, DIODE_DREIECK, PUNKTE(DIODE_DREIECK));
            add_line(canvas, ZDIODE_STRICH, PUNKTE(ZDIODE_STRICH));
            add_line(canvas, WIRE_R_68, PUNKTE(WIRE_R_68));
            break;

        case Symbol::Freilaufdiode:
            add_line(canvas, FL_WIRE_L, PUNKTE(FL_WIRE_L));
            add_line(canvas, FL_WIRE_R, PUNKTE(FL_WIRE_R));
            add_line(canvas, FL_LINKS, PUNKTE(FL_LINKS));
            add_line(canvas, FL_RECHTS, PUNKTE(FL_RECHTS));
            add_line(canvas, FL_OBEN_L, PUNKTE(FL_OBEN_L));
            add_line(canvas, FREILAUF_BOEGEN, PUNKTE(FREILAUF_BOEGEN));
            add_line(canvas, FL_OBEN_R, PUNKTE(FL_OBEN_R));
            add_line(canvas, FL_UNTEN_L, PUNKTE(FL_UNTEN_L));
            add_line(canvas, FL_DREIECK, PUNKTE(FL_DREIECK));
            add_line(canvas, FL_STRICH, PUNKTE(FL_STRICH));
            add_line(canvas, FL_UNTEN_R, PUNKTE(FL_UNTEN_R));
            add_small_text(canvas, "+", 2, 6);
            break;

        case Symbol::PNP:
            add_line(canvas, T_BASIS, PUNKTE(T_BASIS));
            add_line(canvas, T_BALKEN, PUNKTE(T_BALKEN), 5);
            add_line(canvas, PNP_EMITTER, PUNKTE(PNP_EMITTER));
            add_line(canvas, PNP_PFEIL, PUNKTE(PNP_PFEIL));
            add_line(canvas, PNP_KOLLEKTOR, PUNKTE(PNP_KOLLEKTOR));
            break;

        case Symbol::Wechselspannung:
            add_line(canvas, LAMPE_WIRE_L, PUNKTE(LAMPE_WIRE_L));
            add_line(canvas, LAMPE_WIRE_R, PUNKTE(LAMPE_WIRE_R));
            add_circle(canvas, 18, nullptr);
            add_line(canvas, SINUS, PUNKTE(SINUS), 2);
            break;

        case Symbol::Taster:
            add_line(canvas, WIRE_L_40, PUNKTE(WIRE_L_40));
            add_line(canvas, SCHALTER_HEBEL, PUNKTE(SCHALTER_HEBEL));
            add_line(canvas, WIRE_R_80, PUNKTE(WIRE_R_80));
            add_dashed_line(canvas, TASTER_STOESSEL);
            add_line(canvas, TASTER_KNOPF, PUNKTE(TASTER_KNOPF));
            break;

        case Symbol::Relais:
            add_rect(canvas, 4, 16, 22, 28);
            add_line(canvas, REL_SPULE_O, PUNKTE(REL_SPULE_O));
            add_line(canvas, REL_SPULE_U, PUNKTE(REL_SPULE_U));
            add_dashed_line(canvas, REL_WIRKLINIE);
            add_line(canvas, REL_WIRE_L, PUNKTE(REL_WIRE_L));
            add_line(canvas, REL_HEBEL, PUNKTE(REL_HEBEL));
            add_line(canvas, REL_WIRE_R, PUNKTE(REL_WIRE_R));
            break;

        case Symbol::Transformator:
            add_line(canvas, TRAFO_WIRE_L, PUNKTE(TRAFO_WIRE_L));
            add_line(canvas, TRAFO_WIRE_R, PUNKTE(TRAFO_WIRE_R));
            add_circle(canvas, 14, nullptr, 50);
            add_circle(canvas, 14, nullptr, 70);
            break;

        case Symbol::Lautsprecher:
            add_line(canvas, LS_WIRE_O, PUNKTE(LS_WIRE_O));
            add_line(canvas, LS_WIRE_U, PUNKTE(LS_WIRE_U));
            add_rect(canvas, 42, 18, 10, 24);
            add_line(canvas, LS_TRICHTER, PUNKTE(LS_TRICHTER));
            break;

        case Symbol::Masse:
            add_line(canvas, MASSE_STIEL, PUNKTE(MASSE_STIEL));
            add_line(canvas, MASSE_1, PUNKTE(MASSE_1));
            add_line(canvas, MASSE_2, PUNKTE(MASSE_2));
            add_line(canvas, MASSE_3, PUNKTE(MASSE_3));
            break;

        case Symbol::Motor:
        case Symbol::Generator:
        case Symbol::Voltmeter:
        case Symbol::Amperemeter:
        {
            const char *letter = (symbol == Symbol::Motor)     ? "M"
                               : (symbol == Symbol::Generator) ? "G"
                               : (symbol == Symbol::Voltmeter) ? "V"
                                                               : "A";
            add_line(canvas, WIRE_L_40, PUNKTE(WIRE_L_40));
            add_line(canvas, WIRE_R_80, PUNKTE(WIRE_R_80));
            add_circle(canvas, 20, letter);
            break;
        }

        case Symbol::Varistor:
            add_line(canvas, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(canvas, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(canvas, 30, 18, 60, 24);
            add_line(canvas, VARISTOR_STRICH, PUNKTE(VARISTOR_STRICH), 2);
            add_small_text(canvas, "U", 98, 36);
            break;

        case Symbol::Quarz:
            add_line(canvas, Q_WIRE_L, PUNKTE(Q_WIRE_L));
            add_line(canvas, Q_PLATTE_L, PUNKTE(Q_PLATTE_L));
            add_line(canvas, Q_PLATTE_R, PUNKTE(Q_PLATTE_R));
            add_line(canvas, Q_WIRE_R, PUNKTE(Q_WIRE_R));
            add_rect(canvas, 51, 10, 18, 40);
            break;

        case Symbol::Fotodiode:
            add_line(canvas, WIRE_L_44, PUNKTE(WIRE_L_44));
            add_line(canvas, DIODE_DREIECK, PUNKTE(DIODE_DREIECK));
            add_line(canvas, DIODE_STRICH, PUNKTE(DIODE_STRICH));
            add_line(canvas, WIRE_R_68, PUNKTE(WIRE_R_68));
            pfeil(canvas, Punkt{ 26, 0 }, Punkt{ 40, 14 });
            pfeil(canvas, Punkt{ 38, 0 }, Punkt{ 52, 14 });
            break;

        case Symbol::MOSFET:
            add_line(canvas, M_GATE_WIRE, PUNKTE(M_GATE_WIRE));
            add_line(canvas, M_GATE, PUNKTE(M_GATE));
            add_line(canvas, M_KANAL1, PUNKTE(M_KANAL1), 4);
            add_line(canvas, M_KANAL2, PUNKTE(M_KANAL2), 4);
            add_line(canvas, M_KANAL3, PUNKTE(M_KANAL3), 4);
            add_line(canvas, M_DRAIN, PUNKTE(M_DRAIN));
            add_line(canvas, M_SOURCE, PUNKTE(M_SOURCE));
            add_line(canvas, M_MITTE, PUNKTE(M_MITTE));
            add_line(canvas, M_PFEIL, PUNKTE(M_PFEIL), 2);
            add_small_text(canvas, "G", 6, 6);
            add_small_text(canvas, "D", 80, 0);
            add_small_text(canvas, "S", 80, 42);
            break;

        case Symbol::Thyristor:
            add_line(canvas, WIRE_L_44, PUNKTE(WIRE_L_44));
            add_line(canvas, DIODE_DREIECK, PUNKTE(DIODE_DREIECK));
            add_line(canvas, DIODE_STRICH, PUNKTE(DIODE_STRICH));
            add_line(canvas, WIRE_R_68, PUNKTE(WIRE_R_68));
            add_line(canvas, THY_GATE, PUNKTE(THY_GATE), 2);
            add_small_text(canvas, "G", 86, 40);
            break;

        case Symbol::Triac:
            add_line(canvas, TRIAC_WIRE_L, PUNKTE(TRIAC_WIRE_L));
            add_line(canvas, TRIAC_WIRE_R, PUNKTE(TRIAC_WIRE_R));
            add_line(canvas, TRIAC_BALKEN_L, PUNKTE(TRIAC_BALKEN_L));
            add_line(canvas, TRIAC_BALKEN_R, PUNKTE(TRIAC_BALKEN_R));
            add_line(canvas, TRIAC_OBEN, PUNKTE(TRIAC_OBEN), 2);
            add_line(canvas, TRIAC_UNTEN, PUNKTE(TRIAC_UNTEN), 2);
            add_line(canvas, TRIAC_GATE, PUNKTE(TRIAC_GATE), 2);
            add_small_text(canvas, "G", 26, 40);
            break;

        case Symbol::Optokoppler:
            add_line(canvas, OK_LED_OBEN, PUNKTE(OK_LED_OBEN));
            add_line(canvas, OK_LED_DREIECK, PUNKTE(OK_LED_DREIECK), 2);
            add_line(canvas, OK_LED_STRICH, PUNKTE(OK_LED_STRICH));
            add_line(canvas, OK_LED_UNTEN, PUNKTE(OK_LED_UNTEN));
            pfeil(canvas, Punkt{ 42, 22 }, Punkt{ 62, 22 });
            pfeil(canvas, Punkt{ 42, 34 }, Punkt{ 62, 34 });
            add_line(canvas, OK_BALKEN, PUNKTE(OK_BALKEN), 4);
            add_line(canvas, OK_KOLLEKTOR, PUNKTE(OK_KOLLEKTOR));
            add_line(canvas, OK_EMITTER, PUNKTE(OK_EMITTER));
            add_line(canvas, OK_PFEIL, PUNKTE(OK_PFEIL), 2);
            break;

        case Symbol::OPV:
            add_line(canvas, OPV_DREIECK, PUNKTE(OPV_DREIECK));
            add_line(canvas, OPV_MINUS, PUNKTE(OPV_MINUS));
            add_line(canvas, OPV_PLUS, PUNKTE(OPV_PLUS));
            add_line(canvas, OPV_AUSGANG, PUNKTE(OPV_AUSGANG));
            add_small_text(canvas, "-", 40, 6);
            add_small_text(canvas, "+", 39, 34);
            break;

        case Symbol::Spannungsregler:
            add_line(canvas, REG_EIN, PUNKTE(REG_EIN));
            add_line(canvas, REG_AUS, PUNKTE(REG_AUS));
            add_line(canvas, REG_GND, PUNKTE(REG_GND));
            add_rect(canvas, 38, 4, 44, 36);
            add_small_text(canvas, "7805", 43, 12);
            break;

        case Symbol::Solarzelle:
            add_line(canvas, BAT_WIRE_L, PUNKTE(BAT_WIRE_L));
            add_line(canvas, BAT_PLUS, PUNKTE(BAT_PLUS));
            add_line(canvas, BAT_MINUS, PUNKTE(BAT_MINUS), 7);
            add_line(canvas, BAT_WIRE_R, PUNKTE(BAT_WIRE_R));
            pfeil(canvas, Punkt{ 22, 0 }, Punkt{ 40, 14 });
            pfeil(canvas, Punkt{ 80, 0 }, Punkt{ 72, 16 });
            break;

        case Symbol::Mikrofon:
            add_line(canvas, MIK_WIRE_L, PUNKTE(MIK_WIRE_L));
            add_line(canvas, MIK_STRICH, PUNKTE(MIK_STRICH));
            add_line(canvas, MIK_WIRE_R, PUNKTE(MIK_WIRE_R));
            add_circle(canvas, 16, nullptr);
            break;

        case Symbol::Summer:
            add_line(canvas, SUMMER_BODEN, PUNKTE(SUMMER_BODEN));
            add_line(canvas, SUMMER_BEIN1, PUNKTE(SUMMER_BEIN1));
            add_line(canvas, SUMMER_BEIN2, PUNKTE(SUMMER_BEIN2));
            boegen(canvas, 40, 40, 20, 1);
            break;

        case Symbol::Antenne:
            add_line(canvas, ANT_MAST, PUNKTE(ANT_MAST));
            add_line(canvas, ANT_V, PUNKTE(ANT_V));
            break;

        case Symbol::UND:
        case Symbol::ODER:
            add_line(canvas, GATTER_A, PUNKTE(GATTER_A));
            add_line(canvas, GATTER_B, PUNKTE(GATTER_B));
            add_line(canvas, GATTER_Y, PUNKTE(GATTER_Y));
            add_rect(canvas, 40, 4, 40, 52);
            add_small_text(canvas, symbol == Symbol::UND ? "&" : "≥1", 50, 6);
            add_small_text(canvas, "A", 2, 0);
            add_small_text(canvas, "B", 2, 42);
            add_small_text(canvas, "Y", 108, 10);
            break;

        case Symbol::NICHT:
            add_line(canvas, GATTER_EIN, PUNKTE(GATTER_EIN));
            add_line(canvas, NICHT_Y, PUNKTE(NICHT_Y));
            add_rect(canvas, 40, 4, 40, 52);
            kreis(canvas, 84, 30, 4, nullptr, 2);
            add_small_text(canvas, "1", 50, 6);
            add_small_text(canvas, "A", 2, 10);
            add_small_text(canvas, "Y", 108, 10);
            break;

        default:
            neue_symbole(canvas, symbol);
            break;
    }
}


// ------------------------------------------------------------
// Zustand der Seite
// ------------------------------------------------------------

static int current = 0;

static lv_obj_t *label_name       = nullptr;
static lv_obj_t *label_details    = nullptr;
static lv_obj_t *label_erklaerung = nullptr;
static lv_obj_t *label_formel     = nullptr;
static lv_obj_t *label_counter    = nullptr;
static lv_obj_t *symbol_canvas    = nullptr;


static void update_card()
{
    const Bauteil &bauteil = BAUTEILE[current];

    lv_label_set_text(label_name, bauteil.name);
    lv_label_set_text_fmt(label_details,
                          "Formelzeichen: %s\nEinheit: %s",
                          bauteil.formelzeichen, bauteil.einheit);
    lv_label_set_text(label_formel, bauteil.formel);
    lv_label_set_text(label_erklaerung, bauteil.erklaerung);
    lv_label_set_text_fmt(label_counter, "%d / %d", current + 1, ANZAHL);

    draw_symbol(symbol_canvas, bauteil.symbol);
}


static void next_clicked(lv_event_t *event)
{
    current = (current + 1) % ANZAHL;
    update_card();
}

static void prev_clicked(lv_event_t *event)
{
    // Vor der ersten Karte zur letzten springen.
    // "+ ANZAHL" verhindert, dass current negativ wird.
    current = (current - 1 + ANZAHL) % ANZAHL;
    update_card();
}

static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }


// ------------------------------------------------------------
// Seite aufbauen
// ------------------------------------------------------------

void show_bauteile(lv_event_cb_t on_back)
{
    lv_obj_t *screen = create_page("BAUTEILE", on_back != nullptr ? on_back : back_to_elektro);

    label_name = lv_label_create(screen);
    lv_obj_set_style_text_font(label_name, FONT_GROSS, 0);
    lv_obj_set_style_text_color(label_name, lv_color_hex(COLOR_HIGHLIGHT), 0);
    setze_pos(label_name, 15, 45);

    // Leere Fläche, auf der das Schaltzeichen gezeichnet wird
    symbol_canvas = zeichenflaeche_erstellen(screen, 120, 60);
    setze_pos(symbol_canvas, BREITE - 135, 44);

    label_details = lv_label_create(screen);
    setze_pos(label_details, 15, 69);

    label_formel = lv_label_create(screen);
    lv_obj_set_style_text_font(label_formel, FONT_GROSS, 0);
    setze_pos(label_formel, 15, 104);

    // Die Erklärung darf auf dem CYD bis zu 3 Zeilen lang sein
    label_erklaerung = lv_label_create(screen);
    lv_label_set_long_mode(label_erklaerung, LV_LABEL_LONG_WRAP);
    setze_breite(label_erklaerung, BREITE - 30);
    setze_pos(label_erklaerung, 15, 130);

    label_counter = create_nav_bar(screen, prev_clicked, next_clicked);

    update_card();
    show_screen(screen);
}


// ============================================================
// BAUTEIL-QUIZ
// ============================================================
//
// Zeigt ein Schaltzeichen, man wählt aus vier Namen den richtigen
// (auswahl.cpp).

static void quiz_frage(lv_obj_t *bereich, int i)
{
    lv_obj_t *canvas = zeichenflaeche_erstellen(bereich, 120, 60);
    lv_obj_center(canvas);
    draw_symbol(canvas, BAUTEILE[i].symbol);
}

static const char *quiz_antwort(int i)
{
    return BAUTEILE[i].name;
}

static AuswahlQuiz quiz = { "BAUTEIL-QUIZ", ANZAHL, quiz_frage, quiz_antwort, 0, 0 };

void show_bauteil_quiz()
{
    // Jedes Öffnen beginnt eine neue Runde
    quiz.richtige = 0;
    quiz.gestellt = 0;
    show_auswahl_quiz(quiz, back_to_elektro);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void bauteile_fortschritt_zuruecksetzen()
{
    current = 0;
}

int anzahl_bauteile() { return ANZAHL; }


// Für die Suchliste (elektrotechnik.cpp)
static int  liste_anzahl() { return ANZAHL; }
static void liste_text(int i, const char **a, const char **b) { *a = BAUTEILE[i].name; *b = "Bauteil"; }
static void liste_oeffnen(int i, lv_event_cb_t z) { current = i; show_bauteile(z); }

// "extern", weil "const" in C++ sonst nur in dieser Datei sichtbar wäre
extern const ListenQuelle BAUTEILE_QUELLE = { liste_anzahl, liste_text, liste_oeffnen };

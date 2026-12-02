// ============================================================
// INHALT
//
// AUTOMATISCH ERZEUGT von SD_Version/Werkzeuge/flash_inhalt.py
// aus den Textdateien in SD_Version/SD-Karte. Nicht von Hand
// ändern: Textdatei ändern und das Skript neu ausführen.
// ============================================================

#include "screens.h"

// Bilder aus bilder_mechatronik.cpp
void mech_achse_fest(lv_obj_t *f);
void mech_achse_umlaufend(lv_obj_t *f);
void mech_biegung(lv_obj_t *f);
void mech_fehler_bauchig(lv_obj_t *f);
void mech_fehler_parallel(lv_obj_t *f);
void mech_fehler_winkel(lv_obj_t *f);
void mech_fertigungsmass(lv_obj_t *f);
void mech_foerderband(lv_obj_t *f);
void mech_form_lage(lv_obj_t *f);
void mech_gelenkbolzen(lv_obj_t *f);
void mech_gelenkwelle(lv_obj_t *f);
void mech_grenz_spiel(lv_obj_t *f);
void mech_grenz_uebergang(lv_obj_t *f);
void mech_grenz_uebermass(lv_obj_t *f);
void mech_halszapfen(lv_obj_t *f);
void mech_kerbe(lv_obj_t *f);
void mech_kugelzapfen(lv_obj_t *f);
void mech_kurbelwelle(lv_obj_t *f);
void mech_lage_felder(lv_obj_t *f);
void mech_masstoleranz(lv_obj_t *f);
void mech_passungsangabe(lv_obj_t *f);
void mech_planlauf(lv_obj_t *f);
void mech_rundlauf(lv_obj_t *f);
void mech_spielpassung(lv_obj_t *f);
void mech_spurzapfen(lv_obj_t *f);
void mech_stirnzapfen(lv_obj_t *f);
void mech_symmetrie(lv_obj_t *f);
void mech_toleranzfeld(lv_obj_t *f);
void mech_torsion(lv_obj_t *f);
void mech_uebergangspassung(lv_obj_t *f);
void mech_uebermasspassung(lv_obj_t *f);
void mech_welle_abgesetzt(lv_obj_t *f);
void mech_welle_biegsam(lv_obj_t *f);
void mech_welle_glatt(lv_obj_t *f);


// 01_maschinenelemente/1_achsen_und_wellen.txt
static const Thema T_0_1_achsen_und_wellen[] =
{
    {
        "Das Förderband",
        mech_foerderband,
        nullptr,
        "Ein Förderband ist ausgefallen: Auf der Abtriebsseite ist die Achse gebrochen, und das Getriebe läuft ständig heiß.\n"
        "So funktioniert das Band:\n"
        "• Motor und Getriebe treiben über eine WELLE die Antriebsräder an.\n"
        "• Ein Riemen überträgt das Moment auf die Abtriebsräder.\n"
        "• Die Abtriebsräder sind über eine ACHSE miteinander verbunden.",
        nullptr
    },
    {
        "Achse oder Welle?",
        nullptr,
        nullptr,
        "Beide sind lange, runde Bauteile, die in Lagern sitzen. Der Unterschied ist ihre Aufgabe:\n"
        "ACHSE: trägt und stützt drehende Bauteile (z. B. Räder). Sie überträgt KEIN Drehmoment, also keine Energie.\n"
        "WELLE: überträgt Drehbewegungen und Drehmomente und damit Energie (Leistung).",
        "Merksatz: Welle = Drehmoment übertragen, Achse = nur tragen."
    },
    {
        "Achse: Belastung",
        mech_biegung,
        nullptr,
        "Eine Achse wird auf BIEGUNG beansprucht: Die Kraft F (z. B. das Gewicht der Last) drückt quer auf die Achse, die beiden Lager stützen sie ab. Die Achse biegt sich dabei ein wenig durch.\n"
        "Beispiele: Achse eines Bollerwagens, Laufradachse eines Krans, die Abtriebsachse am Förderband. Man braucht sie, um die beiden Räder in zwei Lagern zu führen.",
        nullptr
    },
    {
        "Welle: Belastung",
        mech_torsion,
        nullptr,
        "Eine Welle wird auf TORSION (Verdrehung) beansprucht: An einem Ende wird ein Drehmoment M eingeleitet, am anderen Ende abgenommen. Meist kommt noch Biegung dazu, z. B. durch Zahnräder oder Riemenscheiben.\n"
        "Beispiel: Sägewelle einer Kreissäge. Sie wird von der Riemenscheibe angetrieben und überträgt das Drehmoment auf das Sägeblatt (Antriebswelle).",
        nullptr
    },
    {
        "Glatte Welle",
        mech_welle_glatt,
        nullptr,
        "Überall gleicher Durchmesser, einfach und billig herzustellen (z. B. aus gezogenem Rundstahl).\n"
        "Die Bauteile (Räder, Riemenscheiben) müssen mit Stellringen, Sicherungsringen oder Klemmungen gegen Verschieben gesichert werden.\n"
        "Beispiel: Transmissionswellen, einfache Antriebe.",
        nullptr
    },
    {
        "Abgesetzte Welle",
        mech_welle_abgesetzt,
        nullptr,
        "Die Welle hat Absätze mit verschiedenen Durchmessern.\n"
        "Anforderungen:\n"
        "• Absätze dienen als Anschlag (axiale Position der Bauteile).\n"
        "• Leichte Montage: Die Bauteile werden von der Seite aufgeschoben, jedes bis zu seinem Absatz.\n"
        "Die häufigste Wellenart im Maschinenbau, z. B. Getriebewellen.",
        nullptr
    },
    {
        "Kurbelwelle",
        mech_kurbelwelle,
        nullptr,
        "Die Kurbelwelle hat versetzte Kurbelzapfen, an denen Pleuel angreifen.\n"
        "Anforderung: Bewegungsumwandlung. Sie wandelt eine geradlinige Hin- und Herbewegung in eine Drehbewegung um (Verbrennungsmotor) oder umgekehrt (Kolbenpumpe, Kompressor).",
        nullptr
    },
    {
        "Gelenkwelle",
        mech_gelenkwelle,
        nullptr,
        "Zwei Wellenstücke mit Kreuzgelenken (Kardangelenken) und meist einem Schiebestück dazwischen.\n"
        "Anforderung: Verbindet Baugruppen, die versetzt oder schräg zueinander sind, und gleicht Längenänderungen aus.\n"
        "Beispiel: Antrieb von Traktor zu Anbaugerät, Lkw-Antrieb.",
        nullptr
    },
    {
        "Biegsame Welle",
        mech_welle_biegsam,
        nullptr,
        "Besteht aus mehreren Lagen gewickelter Stahldrähte in einer Schutzhülle.\n"
        "Anforderung: überträgt Drehmoment, auch wenn sich die Lage der Teile ständig ändert (fortlaufende Lageänderung).\n"
        "Beispiel: Biegewelle am Handschleifer, alte Tachowelle, Antrieb von Rohrreinigungsgeräten. Nur für kleine Drehmomente.",
        nullptr
    },
    {
        "Wellendurchmesser",
        nullptr,
        nullptr,
        "Der Durchmesser der Welle muss so groß sein, dass die zulässigen Spannungen für Biegung und Torsion nicht überschritten werden.\n"
        "Ist die Welle zu dünn, verdreht sie sich zu stark, biegt sich durch oder bricht (Dauerbruch).\n"
        "Größeres Drehmoment → größerer Durchmesser.",
        nullptr
    },
    {
        "Durchmesserabstufung",
        mech_welle_abgesetzt,
        nullptr,
        "Wie die Durchmesser abgestuft werden, richtet sich nach:\n"
        "• den Innendurchmessern der Bauteile, die auf die Welle kommen (Kupplung, Dichtring, Lager, Zahnrad),\n"
        "• der Reihenfolge, in der diese Bauteile montiert werden sollen.\n"
        "Jedes Teil muss über die dünneren Stufen bis an seinen Platz geschoben werden können.",
        nullptr
    },
    {
        "Durchmesserübergänge",
        mech_kerbe,
        nullptr,
        "An jedem Absatz entsteht eine Kerbe. Dort sammeln sich die Spannungen (Kerbwirkung), hier bricht eine Welle am ehesten.\n"
        "Deshalb Übergänge so gestalten, dass die Kerbwirkung vermindert wird:\n"
        "• Übergangsradius (Rundung) statt scharfer Kante,\n"
        "• Freistich, möglichst kleine Durchmessersprünge,\n"
        "• glatte Oberfläche im Übergang.",
        nullptr
    },
    {
        "Wellenzapfen",
        nullptr,
        nullptr,
        "Ein Zapfen ist der Teil einer Welle oder Achse, der im Lager läuft. Je nachdem, wo er sitzt und woher die Kraft kommt, gibt es vier Ausführungen:\n"
        "Stirnzapfen, Halszapfen, Kugelzapfen und Spurzapfen.",
        "Stirn- und Halszapfen: Kraft quer zur Welle (radial).\n"
        "Spurzapfen: Kraft längs zur Welle (axial).\n"
        "Kugelzapfen: beweglich in alle Richtungen."
    },
    {
        "Stirnzapfen",
        mech_stirnzapfen,
        nullptr,
        "Der Zapfen sitzt am Ende (an der Stirnseite) der Welle.\n"
        "Die Lagerkraft F wirkt quer zur Welle (radial).\n"
        "Beispiel: Wellenende in einem Gleitlager.",
        nullptr
    },
    {
        "Halszapfen",
        mech_halszapfen,
        nullptr,
        "Der Zapfen sitzt zwischen zwei Wellenabschnitten, die Welle geht also durch das Lager hindurch.\n"
        "Die Lagerkraft F wirkt quer zur Welle (radial).",
        nullptr
    },
    {
        "Kugelzapfen",
        mech_kugelzapfen,
        nullptr,
        "Der Zapfen ist eine Kugel, die in einer Kugelpfanne sitzt.\n"
        "So kann sich das Teil in alle Richtungen schwenken, wie ein Kugelgelenk.\n"
        "Beispiel: Spurstange beim Auto, Gelenke an Gestängen.",
        nullptr
    },
    {
        "Spurzapfen",
        mech_spurzapfen,
        nullptr,
        "Sitzt am unteren Ende einer meist senkrechten Welle und läuft auf einer Spurplatte.\n"
        "Er nimmt Kräfte in Richtung der Wellenachse auf (axial), z. B. das Gewicht der Welle.",
        nullptr
    },
    {
        "Fehler: Winkelversatz",
        mech_fehler_winkel,
        nullptr,
        "Fehler: Das Ritzel führt Schwingungen aus (es taumelt).",
        "Ursache: Die Mittelachsen von Welle und Zapfen sind winklig zueinander verschoben (Winkel)."
    },
    {
        "Fehler: Bauchiger Zapfen",
        mech_fehler_bauchig,
        nullptr,
        "Fehler: Das Ritzel führt Schwingungen aus.",
        "Ursache: Der Wellenzapfen ist rundlich bzw. bauchig, also nicht zylindrisch."
    },
    {
        "Fehler: Parallelversatz",
        mech_fehler_parallel,
        nullptr,
        "Fehler: Das Ritzel läuft unrund.",
        "Ursache: Die Mittelachsen liegen nicht auf einer Linie, sondern sind parallel verschoben (Abstand e)."
    },
    {
        "Prüfung: Sichtprüfung",
        nullptr,
        nullptr,
        "Bevor gemessen wird, wird die Welle angeschaut:\n"
        "• Welle reinigen (Verschmutzungen entfernen) und die Kontaktstellen prüfen.\n"
        "• Die Oberflächen dürfen keine Beschädigungen haben: keine Riefen, Risse oder Brüche, keine Verfärbung durch Hitze.",
        nullptr
    },
    {
        "Prüfung: Maße",
        nullptr,
        nullptr,
        "Die maßliche Prüfung stellt sicher, dass die Montage und die Funktion störungsfrei sind.\n"
        "Werkzeuge: Grenzrachenlehre (Gut- und Ausschussseite) oder Bügelmessschraube.\n"
        "Geprüft wird vor allem an den Lagersitzen und Passungen.",
        nullptr
    },
    {
        "Prüfung: Rundlauf",
        mech_rundlauf,
        nullptr,
        "Form- und Lageprüfung: Die Welle liegt mit ihren Lagerstellen auf zwei Prismen. Die Messuhr tastet den Umfang von der Seite (radial) ab. Dann wird die Welle einmal gedreht.\n"
        "Der Zeigerausschlag ist der Rundlauffehler. Er zeigt, ob der Absatz exzentrisch oder unrund ist.",
        nullptr
    },
    {
        "Prüfung: Planlauf",
        mech_planlauf,
        nullptr,
        "Die Welle liegt wieder auf Prismen. Diesmal tastet die Messuhr die Stirnfläche eines Absatzes ab (in Richtung der Achse, axial). Dann wird gedreht.\n"
        "Der Zeigerausschlag ist der Planlauffehler: Die Stirnfläche steht nicht genau senkrecht zur Achse, sie „taumelt“.",
        nullptr
    },
    {
        "Prüfung: Symmetrie",
        mech_symmetrie,
        nullptr,
        "Prüft, ob eine Nut (z. B. Passfedernut) genau in der Mitte der Welle liegt.\n"
        "Ein Endmaß wird in die Nut gesteckt, die Welle liegt im Prisma und wird mit einem Endmaß ausgerichtet. Die Messuhr misst das Endmaß von oben, dann wird die Welle um 180° gedreht und nochmal gemessen. Beide Werte müssen gleich sein.",
        nullptr
    },
    {
        "Feststehende Achse",
        mech_achse_fest,
        nullptr,
        "Die Achse dreht sich nicht. Sie muss gegen Verdrehen und Verschieben gesichert sein.\n"
        "Das drehende Bauteil (z. B. ein Laufrad) ist mit einem Wälz- oder Gleitlager auf der Achse gelagert.\n"
        "Beispiel: Laufrad eines Krans auf der Kranschiene.",
        nullptr
    },
    {
        "Gelenkbolzen",
        mech_gelenkbolzen,
        nullptr,
        "Ein Gelenkbolzen ist eine kurze, feststehende Achse.\n"
        "Er verbindet ein feststehendes Bauteil (z. B. einen Lagerbock) mit einem beweglichen Bauteil (Gelenkstück), das sich darum drehen kann. Oft mit Lagerbuchse.",
        nullptr
    },
    {
        "Umlaufende Achse",
        mech_achse_umlaufend,
        nullptr,
        "Achse und Räder sind fest verbunden und drehen sich zusammen. Die Achse läuft in zwei Lagern außen.\n"
        "Vorteil: Achse und Räder bilden eine feste Einheit, die auch bei weit auseinanderliegenden Lagern sehr stabil ist.\n"
        "Beispiel: Radsatz eines Eisenbahnwagens.",
        nullptr
    },
    {
        "Zurück zum Förderband",
        mech_foerderband,
        nullptr,
        "1. Die Achse an den Abtriebsrädern ist gebrochen. Worauf wird sie beansprucht?\n"
        "2. Das Getriebe läuft heiß. Was könnte an der Antriebswelle die Ursache sein?",
        "1. Auf Biegung. Mögliche Ursachen für den Bruch: zu dünn ausgelegt, scharfe Kerbe am Absatz (Kerbwirkung), Überlast.\n"
        "2. Z. B. Winkel- oder Parallelversatz zwischen Getriebe und Welle, eine verbogene Welle oder verschlissene, schlecht geschmierte Lager. Prüfen: Ausrichtung, Rundlauf, Planlauf und Lager."
    },
};
static Lernstapel L_0_1_achsen_und_wellen = { "ACHSEN UND WELLEN", ANZAHL_VON(T_0_1_achsen_und_wellen), nullptr, nullptr, 0, "Tippen für die Lösung", 0, T_0_1_achsen_und_wellen };

// 01_maschinenelemente/2_fragen.txt
static const Karte K_0_2_fragen[] =
{
    { "Was überträgt eine Welle?", "Drehmoment und Drehbewegung" },
    { "Was macht eine Achse?", "Trägt drehende Bauteile" },
    { "Belastung einer Achse", "Biegung" },
    { "Belastung einer Welle", "Torsion (meist mit Biegung)" },
    { "Wandelt geradlinige Bewegung in Drehung um", "Kurbelwelle" },
    { "Verbindet versetzte Baugruppen", "Gelenkwelle" },
    { "Für fortlaufende Lageänderung", "Biegsame Welle" },
    { "Absätze als Anschlag, leichte Montage", "Abgesetzte Welle" },
    { "Gleicher Durchmesser über die ganze Länge", "Glatte Welle" },
    { "Wonach richtet sich der Wellendurchmesser?", "Zul. Spannung für Biegung und Torsion" },
    { "Wonach richtet sich die Durchmesserabstufung?", "Bauteile und Montagereihenfolge" },
    { "Warum Radien an Durchmesserübergängen?", "Kerbwirkung vermindern" },
    { "Zapfen am Wellenende, Kraft radial", "Stirnzapfen" },
    { "Zapfen zwischen zwei Wellenabschnitten", "Halszapfen" },
    { "Zapfen nimmt axiale Kraft auf", "Spurzapfen" },
    { "Zapfen, allseitig schwenkbar", "Kugelzapfen" },
    { "Ritzel schwingt, Achsen winklig verschoben", "Winkelversatz" },
    { "Ritzel läuft unrund, Achsen parallel verschoben", "Parallelversatz" },
    { "Messuhr radial am Umfang", "Rundlaufprüfung" },
    { "Messuhr axial an der Stirnfläche", "Planlaufprüfung" },
    { "Liegt die Passfedernut mittig?", "Symmetrieprüfung" },
    { "Prüfmittel für Wellendurchmesser", "Grenzrachenlehre, Bügelmessschraube" },
    { "Achse dreht nicht, Rad im Lager auf der Achse", "Feststehende Achse" },
    { "Achse und Räder drehen zusammen", "Umlaufende Achse" },
    { "Verbindet Lagerbock und Gelenkstück", "Gelenkbolzen" },
};
static uint16_t R_0_2_fragen[ANZAHL_VON(K_0_2_fragen)];
static uint8_t  G_0_2_fragen[(ANZAHL_VON(K_0_2_fragen) + 7) / 8];
static Stapel S_0_2_fragen = { "FRAGEN", K_0_2_fragen, ANZAHL_VON(K_0_2_fragen), R_0_2_fragen, G_0_2_fragen, "g0_2_fragen", false, false, 0, false, false, false };
static AuswahlQuiz Q_0_2_fragen = { "QUIZ", 0, nullptr, nullptr, 0, 0 };

// 02_toleranzen_passungen/1_grundbegriffe.txt
static const Thema T_1_1_grundbegriffe[] =
{
    {
        "Wozu Passungen?",
        nullptr,
        nullptr,
        "Eine Passung beschreibt, wie zwei Teile zueinander passen, z. B. eine Welle in einer Bohrung.\n"
        "Zweck von Passungen:\n"
        "• Austauschbarkeit von Einzelteilen: Jedes Ersatzteil passt, egal wo es gefertigt wurde.\n"
        "• Die Passung gibt an, wie die Teile zueinander passen (lose, fest, dazwischen).\n"
        "• Garantie der Teile: Die Funktion ist sicher, wenn die Maße stimmen.",
        nullptr
    },
    {
        "Nennmaß N",
        mech_toleranzfeld,
        nullptr,
        "Das Nennmaß N ist das Maß, das in der Zeichnung steht, z. B. Ø50. Bohrung und Welle haben bei einer Passung dasselbe Nennmaß.\n"
        "Die Nulllinie im Bild gehört zum Nennmaß. Kein Teil wird genau auf das Nennmaß gefertigt, es darf in einem Bereich (Toleranzfeld) davon abweichen.",
        nullptr
    },
    {
        "Bohrung: Begriffe",
        mech_toleranzfeld,
        "GoB  Höchstmaß Bohrung\n"
        "GuB  Mindestmaß Bohrung\n"
        "ES   oberes Grenzabmaß\n"
        "EI   unteres Grenzabmaß\n"
        "TB   Toleranz Bohrung",
        "Bei der Bohrung werden die Abmaße ES und EI groß geschrieben. Das Toleranzfeld der Bohrung liegt zwischen GuB und GoB.",
        nullptr
    },
    {
        "Bohrung: Formeln",
        nullptr,
        "GoB = N + ES\n"
        "GuB = N + EI\n"
        "TB  = ES - EI\n"
        "TB  = GoB - GuB",
        "Die Abmaße werden mit ihrem Vorzeichen zum Nennmaß addiert. Ist ein Abmaß negativ, wird das Grenzmaß kleiner als das Nennmaß.",
        nullptr
    },
    {
        "Welle: Begriffe",
        mech_toleranzfeld,
        "GoW  Höchstmaß Welle\n"
        "GuW  Mindestmaß Welle\n"
        "es   oberes Grenzabmaß\n"
        "ei   unteres Grenzabmaß\n"
        "Tw   Toleranz Welle",
        "Bei der Welle werden die Abmaße es und ei klein geschrieben. Das Toleranzfeld der Welle liegt zwischen GuW und GoW.",
        nullptr
    },
    {
        "Welle: Formeln",
        nullptr,
        "GoW = N + es\n"
        "GuW = N + ei\n"
        "Tw  = es - ei\n"
        "Tw  = GoW - GuW",
        "Genau wie bei der Bohrung, nur mit kleinen Buchstaben für die Abmaße.",
        nullptr
    },
    {
        "Rechnen: Bohrung",
        nullptr,
        nullptr,
        "Eine Bohrung hat das Maß Ø40 +0,5 / +0,1. Berechne GoB, GuB und TB.",
        "N = 40 mm, ES = +0,5 mm, EI = +0,1 mm\n"
        "GoB = N + ES = 40 + 0,5 = 40,5 mm\n"
        "GuB = N + EI = 40 + 0,1 = 40,1 mm\n"
        "TB = ES - EI = 0,5 - 0,1 = 0,4 mm"
    },
    {
        "Rechnen: Welle",
        nullptr,
        nullptr,
        "Eine Welle hat das Maß Ø40 -0,1 / -0,5. Berechne GoW, GuW und Tw.",
        "N = 40 mm, es = -0,1 mm, ei = -0,5 mm\n"
        "GoW = N + es = 40 - 0,1 = 39,9 mm\n"
        "GuW = N + ei = 40 - 0,5 = 39,5 mm\n"
        "Tw = es - ei = -0,1 - (-0,5) = 0,4 mm"
    },
    {
        "Passungsangabe",
        mech_passungsangabe,
        nullptr,
        "Eine ISO-Passung wird so angegeben: 50 H7 (Bohrung) oder 50 s7 (Welle).\n"
        "50: Nennmaß in mm\n"
        "H bzw. s: Grundabmaß. Der Buchstabe sagt, wo das Toleranzfeld zur Nulllinie liegt.\n"
        "7: Toleranzgrad (Qualität). Die Zahl sagt, wie groß das Toleranzfeld ist.",
        nullptr
    },
    {
        "Groß oder klein?",
        nullptr,
        nullptr,
        "Große Buchstaben (A bis ZC) gelten für Bohrungen (Innenmaße).\n"
        "Kleine Buchstaben (a bis zc) gelten für Wellen (Außenmaße).\n"
        "Eine Passung schreibt man als Bruch oder mit Schrägstrich: Ø22 H7/r6. Oben bzw. zuerst steht immer die Bohrung, dann die Welle.",
        nullptr
    },
    {
        "Merke: Toleranzgrad",
        nullptr,
        "IT-Grad   18-30 mm   30-50 mm\n"
        "IT6        13 µm      16 µm\n"
        "IT7        21 µm      25 µm\n"
        "IT8        33 µm      39 µm",
        "Je größer das Nennmaß und je größer die Qualitätszahl (Toleranzgrad), desto größer das Toleranzfeld.\n"
        "Kleine Zahl = genau (teuer), große Zahl = grob (billig).",
        nullptr
    },
    {
        "Merke: Buchstabe",
        mech_lage_felder,
        nullptr,
        "Je weiter die Buchstaben von H bzw. h entfernt sind, desto weiter ist das Toleranzfeld von der Nulllinie entfernt.\n"
        "H: Das Toleranzfeld der Bohrung beginnt genau an der Nulllinie (EI = 0).\n"
        "h: Das Toleranzfeld der Welle endet genau an der Nulllinie (es = 0).",
        nullptr
    },
};
static Lernstapel L_1_1_grundbegriffe = { "GRUNDBEGRIFFE", ANZAHL_VON(T_1_1_grundbegriffe), nullptr, nullptr, 0, "Tippen für die Lösung", 0, T_1_1_grundbegriffe };

// 02_toleranzen_passungen/2_toleranzangaben.txt
static const Thema T_1_2_toleranzangaben[] =
{
    {
        "Wozu Toleranzen?",
        nullptr,
        nullptr,
        "Kein Teil kann genau auf das Maß gefertigt werden. Die Toleranz sagt, wie weit es abweichen darf.\n"
        "Sinn und Zweck von Toleranzangaben:\n"
        "• Sie garantieren die Austauschbarkeit von Teilen.\n"
        "• Sie ermöglichen die Serienfertigung bei gleichbleibenden Abmessungen.\n"
        "• Sie stellen die Funktion und das Zusammenpassen der Bauteile sicher.",
        nullptr
    },
    {
        "Maßtoleranz",
        mech_masstoleranz,
        nullptr,
        "Beispiel einer Bohrung: 36 +0,5 / -0,1\n"
        "36 ist das Nennmaß N, +0,5 das obere Abmaß ES, -0,1 das untere Abmaß EI.\n"
        "Go = N + ES = 36,5 mm (Höchstmaß)\n"
        "Gu = N + EI = 35,9 mm (Mindestmaß)\n"
        "T = 0,6 mm (Toleranzfeld)",
        nullptr
    },
    {
        "Drei Arten",
        mech_form_lage,
        nullptr,
        "In technischen Zeichnungen gibt es drei Arten von Toleranzangaben:\n"
        "1. Allgemeintoleranzen nach DIN ISO 2768\n"
        "2. Passungen nach DIN ISO 286-1\n"
        "3. Form- und Lagetoleranzen nach DIN ISO 1101",
        nullptr
    },
    {
        "Allgemeintoleranzen",
        nullptr,
        nullptr,
        "Allgemeintoleranzen nach DIN ISO 2768 beschreiben die zulässige Abweichung vom theoretisch genauen Maß in der Zeichnung.\n"
        "Alle Maße ohne eigene Toleranzangabe unterliegen den Allgemeintoleranzen. Sie stehen einmal im Schriftfeld, z. B. „ISO 2768-mK“.",
        "m: Toleranzklasse mittel (für Längenmaße).\n"
        "K: Toleranzklasse für Form und Lage."
    },
    {
        "ISO 2768: Klassen",
        nullptr,
        "Nennmaß        f      m      c\n"
        "über 3-6     ±0,05  ±0,1   ±0,3\n"
        "über 6-30    ±0,1   ±0,2   ±0,5\n"
        "über 30-120  ±0,15  ±0,3   ±0,8\n"
        "über 120-400 ±0,2   ±0,5   ±1,2",
        "Für Längenmaße gibt es vier Klassen:\n"
        "f = fein, m = mittel, c = grob, v = sehr grob.\n"
        "Für Form und Lage gibt es H, K und L (H am genauesten).",
        nullptr
    },
    {
        "Allgemeintol. rechnen",
        nullptr,
        nullptr,
        "In der Zeichnung steht ein Maß 60 ohne Toleranz, im Schriftfeld „ISO 2768-mK“. Zwischen welchen Maßen muss das Teil liegen?",
        "60 mm liegt im Bereich über 30 bis 120 mm.\n"
        "Klasse m: ±0,3 mm\n"
        "Höchstmaß 60,3 mm, Mindestmaß 59,7 mm."
    },
    {
        "Passungen DIN ISO 286",
        nullptr,
        nullptr,
        "Passungen nach DIN ISO 286-1 beschreiben, um welchen Betrag das theoretisch genaue Maß abweichen darf. Die Abmaße stehen nicht in der Zeichnung, sondern in einer Tabelle.\n"
        "• Wellen werden mit kleinen Buchstaben gekennzeichnet, z. B. Ø30 k6.\n"
        "• Bohrungen werden mit großen Buchstaben gekennzeichnet, z. B. Ø30 H7.",
        "Ø30 k6 aus der Tabelle: es = +15 µm, ei = +2 µm.\n"
        "Also GoW = 30,015 mm, GuW = 30,002 mm."
    },
    {
        "Form- und Lagetoleranz",
        mech_form_lage,
        nullptr,
        "Form- und Lagetoleranzen nach DIN ISO 1101 beschreiben die zulässige Abweichung …\n"
        "Formtoleranz: … der Werkstückform von seiner geometrisch idealen Form (z. B. Rundheit, Ebenheit, Geradheit).\n"
        "Lagetoleranz: … von der idealen Lage zweier Teile oder Formelemente zueinander (z. B. Rundlauf, Parallelität).",
        nullptr
    },
    {
        "Toleranzrahmen lesen",
        mech_form_lage,
        nullptr,
        "Links: Rundheit 0,01. Der Umfang des Ø40 muss zwischen zwei Kreisen liegen, die 0,01 mm auseinander sind.\n"
        "Rechts: Rundlauf 0,01 zu A. Beim Drehen um die Bezugsachse A darf die Messuhr am Ø30 höchstens 0,01 mm ausschlagen.\n"
        "Das Dreieck mit A markiert das Bezugselement.",
        nullptr
    },
    {
        "Fertigungsmaß Bohrung",
        mech_fertigungsmass,
        nullptr,
        "Bohrung Ø40 +0,5 / +0,1. Auf welches Maß sollte man fertigen, damit die Bohrung sicher im Toleranzbereich liegt?",
        "Nahe am unteren Abmaß, also knapp über 40,1 mm.\n"
        "Ist die Bohrung noch zu klein, kann man nacharbeiten (weiter ausbohren). Eine zu große Bohrung ist Ausschuss."
    },
    {
        "Fertigungsmaß Welle",
        mech_fertigungsmass,
        nullptr,
        "Welle Ø40 -0,1 / -0,5. Auf welches Maß sollte man fertigen?",
        "Nahe am oberen Abmaß, also knapp unter 39,9 mm.\n"
        "Ist die Welle noch zu dick, kann man nacharbeiten (weiter abdrehen). Eine zu dünne Welle ist Ausschuss."
    },
    {
        "Die sichere Seite",
        nullptr,
        nullptr,
        "Folge: Bohrungsmaß und Wellenmaß liegen beim Fertigen auf der „sicheren Seite“. Sie können noch nachgearbeitet werden, weil noch Material abgetragen werden kann.\n"
        "Bohrung: lieber zu klein als zu groß.\n"
        "Welle: lieber zu dick als zu dünn.",
        nullptr
    },
    {
        "Merke",
        nullptr,
        nullptr,
        "So grob wie möglich, so fein wie nötig!\n"
        "Jede engere Toleranz macht die Fertigung teurer (genauere Maschinen, mehr Prüfen, mehr Ausschuss). Deshalb bekommt ein Maß nur dann eine enge Toleranz, wenn die Funktion es verlangt.",
        nullptr
    },
};
static Lernstapel L_1_2_toleranzangaben = { "TOLERANZANGABEN", ANZAHL_VON(T_1_2_toleranzangaben), nullptr, nullptr, 0, "Tippen für die Lösung", 0, T_1_2_toleranzangaben };

// 02_toleranzen_passungen/3_passungsarten.txt
static const Thema T_1_3_passungsarten[] =
{
    {
        "Drei Passungsarten",
        nullptr,
        nullptr,
        "Je nachdem, wie die Toleranzfelder von Bohrung und Welle zueinander liegen, gibt es drei Passungsarten:\n"
        "• Spielpassung\n"
        "• Übergangspassung\n"
        "• Übermaßpassung\n"
        "Spiel: Die Welle ist kleiner als die Bohrung.\n"
        "Übermaß: Die Welle ist größer als die Bohrung, sie muss hineingepresst werden.",
        nullptr
    },
    {
        "Spielpassung",
        mech_spielpassung,
        nullptr,
        "Das Toleranzfeld der Bohrung liegt ganz ÜBER dem der Welle.\n"
        "Es ist stets Spiel vorhanden, auch wenn die Bohrung am kleinsten und die Welle am größten ist.\n"
        "Anwendung: Teile, die sich bewegen sollen, z. B. eine Welle im Gleitlager.",
        nullptr
    },
    {
        "Spiel: Buchstaben",
        mech_spielpassung,
        nullptr,
        "Spielpassungen ergeben sich, wenn\n"
        "zu H die Buchstaben a bis h\n"
        "zu h die Buchstaben A bis H\n"
        "kommen.\n"
        "Beispiele: H7/f7, H7/g6, H7/h6, G7/h6.",
        nullptr
    },
    {
        "Übermaßpassung",
        mech_uebermasspassung,
        nullptr,
        "Das Toleranzfeld der Bohrung liegt ganz UNTER dem der Welle.\n"
        "Es ist stets Übermaß vorhanden: Die Welle ist immer größer als die Bohrung. Die Teile werden eingepresst oder durch Erwärmen/Abkühlen gefügt (Schrumpfen).\n"
        "Anwendung: feste Verbindungen, z. B. Zahnkranz auf Radkörper, Lagerbuchse im Gehäuse.",
        nullptr
    },
    {
        "Übermaß: Buchstaben",
        mech_uebermasspassung,
        nullptr,
        "Übermaßpassungen ergeben sich, wenn\n"
        "zu H die Buchstaben p bis zc\n"
        "zu h die Buchstaben P bis ZC\n"
        "kommen.\n"
        "Beispiele: H7/r6, H7/s6, H7/u6.\n"
        "Bei sehr groben Toleranzgraden kann es auch bei p noch Übergang sein, also immer die Grenzmaße nachrechnen.",
        nullptr
    },
    {
        "Übergangspassung",
        mech_uebergangspassung,
        nullptr,
        "Die Toleranzfelder von Bohrung und Welle überdecken sich.\n"
        "Es ist Spiel oder Übermaß vorhanden, je nachdem, welche Teile zufällig zusammenkommen.\n"
        "Anwendung: Teile, die genau sitzen und sich trotzdem noch (mit leichtem Druck) montieren lassen sollen, z. B. Zahnräder, Riemenscheiben, Wälzlagerringe.",
        nullptr
    },
    {
        "Übergang: Buchstaben",
        mech_uebergangspassung,
        nullptr,
        "Übergangspassungen ergeben sich, wenn\n"
        "zu H die Buchstaben j (js) bis n\n"
        "zu h die Buchstaben J (JS) bis N\n"
        "kommen.\n"
        "Beispiele: H7/k6, H7/n6, J7/h6.",
        nullptr
    },
    {
        "Einheitsbohrung",
        mech_lage_felder,
        nullptr,
        "Damit man nicht zu viele Werkzeuge braucht, nimmt man für alle Bohrungen dasselbe Grundabmaß H und wählt nur die Welle passend aus. Das heißt System Einheitsbohrung.\n"
        "H7/f7 → Spiel, H7/k6 → Übergang, H7/s6 → Übermaß\n"
        "Vorteil: Bohrungen braucht man nur mit wenigen Reibahlen und Lehrdornen.",
        nullptr
    },
    {
        "Einheitswelle",
        nullptr,
        nullptr,
        "Umgekehrt: Alle Wellen haben das Grundabmaß h, die Art der Passung wird über die Bohrung gewählt. Das heißt System Einheitswelle.\n"
        "F7/h6 → Spiel, K7/h6 → Übergang, S7/h6 → Übermaß\n"
        "Sinnvoll bei langen, glatten Wellen (z. B. aus gezogenem Rundstahl), auf denen mehrere Teile mit verschiedenen Passungen sitzen.",
        nullptr
    },
    {
        "Welche Passungsart?",
        nullptr,
        nullptr,
        "Bestimme die Passungsart:\n"
        "a) H7/g6\n"
        "b) H7/s6\n"
        "c) H7/k6\n"
        "d) F8/h7",
        "a) Spielpassung (g liegt zwischen a und h)\n"
        "b) Übermaßpassung (s liegt zwischen p und zc)\n"
        "c) Übergangspassung (k liegt zwischen j und n)\n"
        "d) Spielpassung (F liegt zwischen A und H)"
    },
};
static Lernstapel L_1_3_passungsarten = { "PASSUNGSARTEN", ANZAHL_VON(T_1_3_passungsarten), nullptr, nullptr, 0, "Tippen für die Lösung", 0, T_1_3_passungsarten };

// 02_toleranzen_passungen/4_grenzpassungen.txt
static const Thema T_1_4_grenzpassungen[] =
{
    {
        "Grenzpassungen",
        nullptr,
        nullptr,
        "Weil Bohrung und Welle Toleranzen haben, ist auch das Spiel bzw. Übermaß nicht genau festgelegt. Es liegt zwischen zwei Grenzen:\n"
        "Mindestmaß P(M) = jeweils kleinste zugelassene Passung.\n"
        "Höchstmaß P(H) = jeweils größte zugelassene Passung.\n"
        "Damit gibt es: Mindest- und Höchstspiel, Mindest- und Höchstübermaß.",
        nullptr
    },
    {
        "Spielpassung",
        mech_grenz_spiel,
        "PSH = GoB - GuW\n"
        "PSM = GuB - GoW",
        "Höchstspiel PSH: Die Bohrung ist am größten, die Welle am kleinsten.\n"
        "Mindestspiel PSM: Die Bohrung ist am kleinsten, die Welle am größten.",
        nullptr
    },
    {
        "Übergangspassung",
        mech_grenz_uebergang,
        "PSH = GoB - GuW  (Höchstspiel)\n"
        "PÜH = GuB - GoW  (Höchstübermaß)",
        "Bei der Übergangspassung kann es Spiel oder Übermaß geben. Deshalb rechnet man die beiden äußersten Fälle aus:\n"
        "Ein Ergebnis ist positiv (Spiel), das andere negativ (Übermaß).",
        nullptr
    },
    {
        "Übermaßpassung",
        mech_grenz_uebermass,
        "PÜM = GoB - GuW\n"
        "PÜH = GuB - GoW",
        "Mindestübermaß PÜM: Bohrung am größten, Welle am kleinsten.\n"
        "Höchstübermaß PÜH: Bohrung am kleinsten, Welle am größten.\n"
        "Das Ergebnis ist negativ, das Minus heißt „Übermaß“.",
        nullptr
    },
    {
        "Eine Formel für alles",
        nullptr,
        "GoB - GuW\n"
        " = größtes Spiel\n"
        "   oder kleinstes Übermaß\n"
        "GuB - GoW\n"
        " = kleinstes Spiel\n"
        "   oder größtes Übermaß",
        "Alle Grenzpassungen kommen aus nur zwei Rechnungen:\n"
        "Positiv = Spiel, negativ = Übermaß.",
        nullptr
    },
    {
        "Beispiel Ø18 G7/h6",
        nullptr,
        nullptr,
        "Welle im Gleitlager. Aus der Tabelle:\n"
        "G7: ES = +24 µm, EI = +6 µm\n"
        "h6: es = 0 µm, ei = -11 µm\n"
        "Berechne die Grenzmaße, das Höchstspiel und das Mindestspiel.",
        "GoB = 18 + 0,024 = 18,024 mm\n"
        "GuB = 18 + 0,006 = 18,006 mm\n"
        "GoW = 18 + 0 = 18,000 mm\n"
        "GuW = 18 - 0,011 = 17,989 mm\n"
        "PSH = GoB - GuW = 18,024 - 17,989 = 0,035 mm\n"
        "PSM = GuB - GoW = 18,006 - 18,000 = 0,006 mm\n"
        "Beide positiv: Spielpassung."
    },
    {
        "Beispiel Ø22 H7/r6",
        nullptr,
        nullptr,
        "Bohrung mit eingepresster Gleitlagerbuchse. Aus der Tabelle:\n"
        "H7: ES = +21 µm, EI = 0 µm\n"
        "r6: es = +41 µm, ei = +28 µm\n"
        "Berechne Mindest- und Höchstübermaß.",
        "GoB = 22,021 mm, GuB = 22,000 mm\n"
        "GoW = 22,041 mm, GuW = 22,028 mm\n"
        "PÜM = GoB - GuW = 22,021 - 22,028 = -0,007 mm\n"
        "PÜH = GuB - GoW = 22,000 - 22,041 = -0,041 mm\n"
        "Beide negativ: Übermaßpassung (7 bis 41 µm Übermaß)."
    },
    {
        "Beispiel Ø40 H7/n6",
        nullptr,
        nullptr,
        "Zahnrad auf einer Welle. Aus der Tabelle:\n"
        "H7: ES = +25 µm, EI = 0 µm\n"
        "n6: es = +33 µm, ei = +17 µm\n"
        "Berechne Höchstspiel und Höchstübermaß.",
        "GoB = 40,025 mm, GuB = 40,000 mm\n"
        "GoW = 40,033 mm, GuW = 40,017 mm\n"
        "PSH = GoB - GuW = 40,025 - 40,017 = +0,008 mm\n"
        "PÜH = GuB - GoW = 40,000 - 40,033 = -0,033 mm\n"
        "Einmal Spiel, einmal Übermaß: Übergangspassung."
    },
    {
        "Beispiel Ø25 H7/g6",
        nullptr,
        nullptr,
        "Aus der Tabelle:\n"
        "H7: ES = +21 µm, EI = 0 µm\n"
        "g6: es = -7 µm, ei = -20 µm\n"
        "Berechne Höchst- und Mindestspiel.",
        "GoB = 25,021 mm, GuB = 25,000 mm\n"
        "GoW = 24,993 mm, GuW = 24,980 mm\n"
        "PSH = 25,021 - 24,980 = 0,041 mm\n"
        "PSM = 25,000 - 24,993 = 0,007 mm\n"
        "Spielpassung."
    },
    {
        "Mit Abmaßen rechnen",
        nullptr,
        "PSH bzw. PÜM = ES - ei\n"
        "PSM bzw. PÜH = EI - es",
        "Man kann auch direkt mit den Abmaßen rechnen, das Nennmaß fällt weg:\n"
        "Beispiel G7/h6: ES - ei = 24 - (-11) = 35 µm, EI - es = 6 - 0 = 6 µm. Gleiches Ergebnis wie mit den Grenzmaßen.",
        nullptr
    },
};
static Lernstapel L_1_4_grenzpassungen = { "GRENZPASSUNGEN", ANZAHL_VON(T_1_4_grenzpassungen), nullptr, nullptr, 0, "Tippen für die Lösung", 0, T_1_4_grenzpassungen };

// 02_toleranzen_passungen/5_abkuerzungen.txt
static const Karte K_1_5_abkuerzungen[] =
{
    { "N", "Nennmaß" },
    { "GoB", "Höchstmaß Bohrung" },
    { "GuB", "Mindestmaß Bohrung" },
    { "ES", "oberes Grenzabmaß Bohrung" },
    { "EI", "unteres Grenzabmaß Bohrung" },
    { "TB", "Toleranz Bohrung" },
    { "GoW", "Höchstmaß Welle" },
    { "GuW", "Mindestmaß Welle" },
    { "es", "oberes Grenzabmaß Welle" },
    { "ei", "unteres Grenzabmaß Welle" },
    { "Tw", "Toleranz Welle" },
    { "PSH", "Höchstspiel" },
    { "PSM", "Mindestspiel" },
    { "PÜH", "Höchstübermaß" },
    { "PÜM", "Mindestübermaß" },
    { "H7: das H", "Grundabmaß (Lage des Feldes)" },
    { "H7: die 7", "Toleranzgrad (Größe des Feldes)" },
    { "Große Buchstaben", "Bohrungen" },
    { "Kleine Buchstaben", "Wellen" },
    { "H mit a bis h", "Spiel" },
    { "H mit j bis n", "Übergang" },
    { "H mit p bis zc", "Übermaß" },
    { "ISO 2768-mK: m", "Toleranzklasse mittel" },
    { "ISO 2768-mK: K", "Toleranzklasse Form und Lage" },
    { "DIN ISO 286", "Passungen" },
    { "DIN ISO 1101", "Form- und Lagetoleranzen" },
    { "DIN ISO 2768", "Allgemeintoleranzen" },
};
static uint16_t R_1_5_abkuerzungen[ANZAHL_VON(K_1_5_abkuerzungen)];
static uint8_t  G_1_5_abkuerzungen[(ANZAHL_VON(K_1_5_abkuerzungen) + 7) / 8];
static Stapel S_1_5_abkuerzungen = { "ABKÜRZUNGEN", K_1_5_abkuerzungen, ANZAHL_VON(K_1_5_abkuerzungen), R_1_5_abkuerzungen, G_1_5_abkuerzungen, "g1_5_abkuerzung", true, false, 0, false, false, false };
static AuswahlQuiz Q_1_5_abkuerzungen = { "QUIZ", 0, nullptr, nullptr, 0, 0 };


// ------------------------------------------------------------
// Bereiche (Knöpfe im Hauptmenü)
// ------------------------------------------------------------

static const BereichEintrag E_0[] =
{
    { E_LERNKARTEN, "ACHSEN UND WELLEN", "ACHSEN UND WELLEN", &L_0_1_achsen_und_wellen, nullptr, nullptr },
    { E_KARTEIKARTEN, "FRAGEN", "FRAGEN", nullptr, &S_0_2_fragen, nullptr },
    { E_QUIZ, "QUIZ", "QUIZ", nullptr, &S_0_2_fragen, &Q_0_2_fragen },
};

static const BereichEintrag E_1[] =
{
    { E_LERNKARTEN, "GRUNDBEGRIFFE", "GRUNDBEGRIFFE", &L_1_1_grundbegriffe, nullptr, nullptr },
    { E_LERNKARTEN, "TOLERANZANGABEN", "TOLERANZANGABEN", &L_1_2_toleranzangaben, nullptr, nullptr },
    { E_LERNKARTEN, "PASSUNGSARTEN", "PASSUNGSARTEN", &L_1_3_passungsarten, nullptr, nullptr },
    { E_LERNKARTEN, "GRENZPASSUNGEN", "GRENZPASSUNGEN", &L_1_4_grenzpassungen, nullptr, nullptr },
    { E_KARTEIKARTEN, "ABKÜRZUNGEN", "ABKÜRZUNGEN", nullptr, &S_1_5_abkuerzungen, nullptr },
    { E_QUIZ, "QUIZ", "QUIZ", nullptr, &S_1_5_abkuerzungen, &Q_1_5_abkuerzungen },
};

extern const Bereich BEREICHE[] =
{
    { "MASCH.-ELEMENTE", "MASCHINEN-\n"
      "ELEMENTE", E_0, ANZAHL_VON(E_0) },
    { "PASSUNGEN", "TOLERANZEN\n"
      "PASSUNGEN", E_1, ANZAHL_VON(E_1) },
};

extern const int ANZAHL_BEREICHE = ANZAHL_VON(BEREICHE);

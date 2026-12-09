# Robootika iseseisev arendusprojekt

## Projekt Müts: ultraheliradar

Arduino-põhine radar, mis pöörab ultraheli-kaugusandurit servo abil ja joonistab ümbruse kaardi arvutiekraanile. Esemed paistavad poolringikujulisel radaripildil täppidena õiges suunas ja õigel kaugusel.

- **Riistvara:** Arduino UNO R4 WiFi, TinkerKit sensorkilp, HC-SR04 ultraheli-kaugusandur, servo Miuzei MF90 (mikroservo).
- **Seis:** seade on kokku pandud ja kood töötab riistvaraga. Arduino kood: [`src/radar_test/radar_test.ino`](src/radar_test/radar_test.ino), radarivaade: [`src/radar.html`](src/radar.html) (ava Chrome'is või Edge'is).
- **Dokumentatsioon:** [`docs/PROJEKTIDOKUMENTATSIOON.md`](docs/PROJEKTIDOKUMENTATSIOON.md)
- **Komponendid:** [`hardware/komponentide-loetelu.md`](hardware/komponentide-loetelu.md)

---

See repositoorium on mõeldud IFI6203.DT kursuse "Robootika" üliõpilastele.  
Iga meeskond **forkib** selle repo ja dokumenteerib siin oma seadme/projekti:
- *mis probleemi lahendate ja miks see seade kasulik on;*
- *millest seade koosneb (riistvara, kood, 3D prinditud detailid jne);*
- *kuidas seade töötab;*
- *kuidas seda uuesti ehitada.*

## Kuidas seda repo't kasutada

1. Vajuta ülal paremas nurgas **Fork**.
2. Muuda `docs/PROJEKTIDOKUMENTATSIOON.md` enda projekti järgi.
3. Pane kogu kood kataloogi `src/`.
4. Pane skeemid ja riistvara info kataloogi `hardware/`.
5. Lisa pildid / videod kataloogi `media/`.
6. Commiti regulaarselt (isegi pooleliolevad sammud on okei – oluline on arengulugu).

## Projekti minimaalne sisu hindamiseks

- Täidetud dokumentatsioon failis `docs/PROJEKTIDOKUMENTATSIOON.md`
- Töötav kood failis/failides `src/`
- Ühendusskeem (foto / joonis / Fritzing eksport `hardware/wiring-diagram.png`)
- Komponentide loetelu koos linkidega `hardware/komponentide-loetelu.md`

## Meeskond

- Õppeaine: IFI6203.DT Robootika  
- Autor(id): Samuel Beekmann, Marcus Haljasoks ja Kevin Saluste  
- Aasta / semester: 2026 sügis  

> NB! Ärge kustutage osi, mis on nõutud, küll aga võite lisada lisafaile (katsetused, logid, alternatiivsed skeemid jne).

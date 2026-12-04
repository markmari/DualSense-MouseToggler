# Integrazione con Steam Big Picture Mode

## Perché evitare il tasto PS nelle combinazioni
Steam Input riserva il tasto **PS (Guide)** per le proprie combinazioni globali (*Guide Button Chord Configuration*), tra cui:
- `PS + Stick Destro`: movimento mouse integrato di Steam (spesso lento o non personalizzabile per singolo click complesso)
- `PS + R2`: cattura schermata
- `PS + Quadrato`: apertura tastiera su schermo

Utilizzare `PS` come tasto di attivazione del nostro mapper genererebbe azioni indesiderate su Steam contemporaneamente al cambio modalità.

## Combinazioni consigliate
- **`Create + Options`** (default): facilmente raggiungibili con i pollici, mai usati contemporaneamente nella navigazione dei menu di Steam.
- **`L3 + R3`**: pressione simultanea dei due analogici; comoda con una sola mano, utile se non si è in un gioco.

## Gestione del Debounce sul Toggle
Quando l'utente preme `Create + Options`, il loop HID legge il controller centinaia di volte al secondo. La macchina a stati deve implementare un meccanismo di **edge-detection (fronte di salita)**:
- Il cambio di stato avviene **una sola volta** nell'istante in cui entrambi i tasti risultano premuti.
- Il sistema non effettua un nuovo cambio finché almeno uno dei due tasti non viene rilasciato.

## Tastiera Virtuale e privilegi Windows (UIPI)
L'azione `OPEN_VIRTUAL_KEYBOARD` (default: `TOUCHPAD_CLICK`) richiama la tastiera su schermo (`Win + Ctrl + O`).
- Su Windows, `osk.exe` è protetto da UIPI (*User Interface Privilege Isolation*): affinché i click emulati tramite `SendInput` vengano accettati dalla tastiera di sistema, l'applicazione deve essere eseguita con privilegi elevati (Amministratore) oppure affiancata a una tastiera a livello utente.
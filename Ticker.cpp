#include<Arduino.h>
#include <Ticker.h>

Ticker::Ticker(unsigned long Tickerdelay, unsigned long previousMillis, bool attached) {
    _TickerDelay = Tickerdelay;
    _previousMillis = previousMillis;
    _attached = attached;
    _callback = nullptr;
}

void Ticker::attach(void (*callback)(), unsigned long tickerDelay) {    //Registreert een callbackfunctie en ontvangt de gewenste delay.
    _callback = callback;                // Slaat de meegegeven callbackfunctie op.
    _TickerDelay = tickerDelay;         // slaat de ingestelde delay op
    _attached = true;                  // Activeert de Ticker.
}

void Ticker::detach() {     // Schakelt de Ticker uit.
    _attached = false;      // Zet de Ticker op inactief.
    _callback = nullptr;    // Verwijdert de geregistreerde callbackfunctie.
}

void Ticker::updateDelay(unsigned long Tickerdelay) {
    _TickerDelay =Tickerdelay; //update voor de delay
}

int Ticker::handle(void) {
    if (_attached && _callback != nullptr) {                                     // Controleert of de Ticker actief is en er een callback geregistreerd is.
        if (millis() - _previousMillis >= _TickerDelay) {                          // Controleert of de ingestelde delay verstreken is

            _previousMillis = millis();                                         // Slaat het huidige tijdstip op als vorige uitvoertijd.
            _callback();                                                        // Voert de geregistreerde callbackfunctie uit.
            return 1;                                                           //callback is uitgevoerd
        }
    }
    return 0;                                                                   //callback niet uitgevoerd
}
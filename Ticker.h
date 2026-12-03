#ifndef TICKER_H
    #define TICKER_H
    class Ticker {
    private:
        unsigned long _TickerDelay = 0; /*unsigned long kan alleen positieve waarden hebben*/
        void (*_callback)()= nullptr;
        bool _attached = false;
        unsigned long _previousMillis = 0; /*slaat de vorige waarden op*/

    public:
        void attach(void(*callback)(),unsigned long tickerdelay);
        void detach();  /*dit is mijn detach functie*/
        void updateDelay(unsigned long delay); /*dit zorgt er voor dat ik mijn delay dynamisch kan aanpassen*/
        
        Ticker() = default;
        Ticker(unsigned long Tickerdelay, unsigned long previousMillis, bool attached);
        int handle (void);
    };
    
#endif 

  #include <BleKeyboard.h>
  #include <SPI.h>
  #include <MFRC522.h>

  #define SS_PIN   5
  #define RST_PIN  22
  #define PIN_LED  4

  BleKeyboard bleKeyboard("NFC Reader", "frapjega");
  MFRC522 rfc(SS_PIN, RST_PIN);

  bool wasConnected = false;

  // Aggiorna e restituisce lo stato della connessione BLE,
  // stampando un messaggio solo quando cambia.
  bool updateConnectionStatus() {
    bool isConnected = bleKeyboard.isConnected();
    if (isConnected != wasConnected) {
      Serial.println(isConnected ? "Connected" : "Disconnected");
      wasConnected = isConnected;
    }
    return isConnected;
  }

  // Tenta di rilevare e leggere una tessera NFC.
  bool detectCard() {
    byte bufferATQA[2]; // FIX: Array di 2 byte per evitare overflow di memoria
    byte bufferSize = sizeof(bufferATQA);
    
    // Sveglia il tag e tenta la lettura del seriale
    return (rfc.PICC_RequestA(bufferATQA, &bufferSize) == rfc.STATUS_OK && rfc.PICC_ReadCardSerial());
  }

  // Restituisce l'UID della tessera come stringa esadecimale maiuscola
  String getCardUID() {
    String uid = "";
    for (byte i = 0; i < rfc.uid.size; i++) {
      if (i > 0) uid += "";
      if (rfc.uid.uidByte[i] < 0x10) uid += "0";
      uid += String(rfc.uid.uidByte[i], HEX);
    }
    uid.toUpperCase();
    return uid;
  }

  void setup() {
    Serial.begin(115200);
    delay(1000); 
    Serial.println("Starting...");

    bleKeyboard.begin();

    pinMode(PIN_LED, OUTPUT);
    digitalWrite(PIN_LED, LOW);

    SPI.begin();

    // FIX: L'inizializzazione del chip va tassativamente PRIMA del rallentamento del clock
    rfc.PCD_Init();
    SPI.setClockDivider(SPI_CLOCK_DIV4); // Mantiene l'SPI stabile a 4MHz per il modulo MINI

    rfc.PCD_SetAntennaGain(rfc.RxGain_max);

    Serial.println("READY!");
  }

  void loop() {
    if (!updateConnectionStatus()) {
      delay(100);
      return;
    }

    if (detectCard()) {
      String cardUID = getCardUID();

      Serial.print("Card detected! UID: ");
      Serial.println(cardUID);

      // Scrive l'UID come se fosse una tastiera fisica
      Serial.println("Sending via BLE...");
      bleKeyboard.print(cardUID);  
      bleKeyboard.write(KEY_RETURN); // Opzionale: preme "Invio" dopo aver scritto l'UID
      Serial.println("Sent."); 

      // Feedback visivo con il LED
      digitalWrite(PIN_LED, HIGH);
      delay(500);
      digitalWrite(PIN_LED, LOW);

      rfc.PICC_HaltA();
    }

    delay(100);
  }

![Project Image](https://res.cloudinary.com/dhmxvivgg/image/upload/v1785954291/etyra_seo/projects/project_2555dd7f-ee38-4712-a3b5-2ca6668e2f8d.jpg)

[English](README.md) | [Romanian](README-ro.md)

---

# Sistem de Alertă pentru Temperatură Inteligent pentru Începători 🚀

Bine ați venit la ghidul "Sistem de Alertă pentru Temperatură Inteligent pentru Începători"! Acest proiect este conceput pentru a ajuta pasionații de electronică și studenții la inginerie să creeze un sistem simplu, dar eficient de alertă pentru temperatură folosind un [DHT22 Temperature & Humidity Sensor [RO Market]](https://electronicmarket.ro/en-gb/digital-temperature-humidity-sensor-module-dht22-am2302) și un [RGB LED Module (Keyes) [RO Market]](https://electronicmarket.ro/product/ky-016-modul-senzor-led-rgb). Sistemul oferă alerte vizuale prin schimbări de culoare bazate pe praguri de temperatură.

## Prezentare Generală 💡

În acest proiect, veți învăța cum să configurați un sistem de monitorizare a temperaturii care schimbă culoarea unui LED RGB pentru a indica intervalul curent de temperatură. Acest proiect este perfect pentru cei care sunt noi în lumea Arduino și a sistemelor încorporate.

### Componente Cheie

- [Arduino Uno R3](https://electronicmarket.ro/product/arduino-uno-r3-smd-board-cu-cablu-usb)
- [DHT22 Temperature & Humidity Sensor [RO Market]](https://electronicmarket.ro/en-gb/digital-temperature-humidity-sensor-module-dht22-am2302)
- [400 Tie-Points Breadboard (Half Size) [RO Market]](https://electronicmarket.ro/product/400-puncte-fara-lipire-breadboard)
- [RGB LED Module (Keyes) [RO Market]](https://electronicmarket.ro/product/ky-016-modul-senzor-led-rgb)
- [Dupont Jumper Wires (Male-to-Male) [RO Market]](https://electronicmarket.ro/product/cabluri-jumper-de-20-cm-cu-40-de-pini-de-la-tata-la-tata)

## Teoria Funcționării 🔧

Sistemul utilizează un senzor DHT22 pentru a măsura temperatura ambientală. Pe baza pragurilor predefinite, LED-ul RGB își schimbă culoarea pentru a reprezenta vizual intervalul de temperatură:

- **Albastru**: Temperatura este sub intervalul confortabil.
- **Verde**: Temperatura este în intervalul confortabil.
- **Roșu**: Temperatura este peste intervalul confortabil.

## Configurarea Hardware 🔌

### Tabelul Componențelor

| Componentă | Pin pe Componentă    | Pin pe [Arduino Uno R3](https://electronicmarket.ro/product/arduino-uno-r3-smd-board-cu-cablu-usb) |
|------------|----------------------|--------------------------------------|
| Senzor DHT22 | Pin de Date          | Pin Digital 2                        |
| Modul LED RGB | Pini RED, GREEN, BLUE | Pini Digitali 9, 10, 11              |
| Modul LED RGB | Pin Catod Comun     | Ground                              |

### Descrierea Conexiunilor

1. **Senzor DHT22**:
   - Conectați pinul de date la Pinul Digital 2 pe Arduino.
   - Conectați pinii de alimentare și masă la 5V și respectiv GND.

2. **Modul LED RGB**:
   - Conectați pinii RED, GREEN și BLUE la Pinii Digitali 9, 10 și 11.
   - Conectați catodul comun la GND.

> **Descrierea Diagramei de Conexiuni**: Aranjați componentele pe [400 Tie-Points Breadboard (Half Size) [RO Market]](https://electronicmarket.ro/product/400-puncte-fara-lipire-breadboard) cu senzorul DHT22 și modulul LED RGB pe părți opuse. Folosiți [Dupont Jumper Wires (Male-to-Male) [RO Market]](https://electronicmarket.ro/product/cabluri-jumper-de-20-cm-cu-40-de-pini-de-la-tata-la-tata) pentru a conecta componentele la Arduino.

## Implementarea Software 🛠️

### Schița Arduino

```cpp
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT22

#define RED_PIN 9
#define GREEN_PIN 10
#define BLUE_PIN 11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
}

void loop() {
  float temperature = dht.readTemperature();
  
  if (isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  
  Serial.print("Temperature: ");
  Serial.println(temperature);

  if (temperature < 20) {
    setLEDColor(0, 0, 255); // Albastru
  } else if (temperature >= 20 && temperature <= 25) {
    setLEDColor(0, 255, 0); // Verde
  } else {
    setLEDColor(255, 0, 0); // Roșu
  }
  
  delay(2000);
}

void setLEDColor(int red, int green, int blue) {
  analogWrite(RED_PIN, red);
  analogWrite(GREEN_PIN, green);
  analogWrite(BLUE_PIN, blue);
}
```

## Testare și Calibrare ⚙️

1. **Încărcați Schița**: Conectați [Arduino Uno R3](https://electronicmarket.ro/product/arduino-uno-r3-smd-board-cu-cablu-usb) la computerul dumneavoastră și încărcați schița.
2. **Deschideți Monitorul Serial**: Verificați citirile de temperatură și asigurați-vă că culoarea LED-ului RGB se schimbă conform așteptărilor.
3. **Calibrați Pragurile**: Ajustați pragurile de temperatură în cod pentru a se potrivi cu setările dorite.

### Exemplu de Ieșire Monitor Serial

```
Temperature: 18.50
Temperature: 22.30
Temperature: 26.00
```

## Probleme Comune ⚠️

1. **Senzor DHT22 Nu Citește**: Asigurați-vă că pinul de date este conectat corect și că biblioteca senzorului este instalată.
2. **LED RGB Nu Se Aprinde**: Verificați conexiunile și asigurați-vă că sunt folosiți pinii corecți.
3. **Afișare Culoare Incorectă**: Verificați conexiunile PWM și asigurați-vă că logica codului corespunde intervalelor de temperatură dorite.

## Pași Următori 🔭

1. **Adăugați Alerte de Umiditate**: Extindeți sistemul pentru a monitoriza umiditatea și a oferi alerte printr-un LED suplimentar sau un buzzer.
2. **Integrare Wi-Fi**: Implementați un modul Wi-Fi pentru a trimite alerte de temperatură către o aplicație de smartphone.
3. **Înregistrare Date**: Utilizați un modul de card SD pentru a înregistra datele de temperatură în timp pentru analiză.

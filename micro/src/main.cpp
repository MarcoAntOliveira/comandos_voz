/*
 * Projeto: Automação de Ar condicionado com ESP32
 * Sensor: LM35 (entrada analógica)
 * Saída: Emissor IR usando biblioteca IRremoteESP8266
 * Autor original: Deividson Calixto
 * Adaptação: Marcos (ESP32)
 */

#include <Arduino.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>

// Define o pino usado pelo emissor IR (você pode mudar, ex: 4, 12, 13, 23...)
#define PINO_IR 4

// Objeto para envio do sinal IR
IRsend irsend(PINO_IR);

// Padrão do sinal RAW do ar condicionado Samsung
unsigned int S_pwr[349] = {
  616,17840,3032,8928,528,468,528,1464,528,464,528,468,528,468,528,468,528,468,524,472,524,472,524,1488,
  508,488,452,540,452,1540,524,472,524,468,528,1464,528,1460,528,1460,532,1460,528,1464,528,468,528,468,
  524,472,524,492,508,488,452,544,496,496,524,472,524,472,528,468,528,464,532,464,532,464,528,464,532,464,
  532,464,532,464,532,464,528,468,528,468,528,468,528,468,524,492,512,484,452,544,496,496,524,472,524,472,
  528,464,532,464,532,464,532,464,532,460,532,1460,532,1456,532,1460,532,1460,560,2932,3032,8932,512,1480,
  520,476,524,468,528,468,532,464,532,460,536,460,532,464,532,464,532,1456,532,464,532,464,532,1460,528,468,
  528,1484,508,1480,500,1492,524,1464,532,1456,536,1456,532,464,532,464,532,460,532,464,532,464,532,464,532,
  464,528,468,528,468,528,488,512,484,496,500,520,472,528,468,528,468,532,460,536,460,532,464,532,464,532,
  460,532,464,532,464,532,464,532,464,528,468,528,468,528,488,512,484,512,484,496,496,528,468,524,472,528,
  468,528,464,532,464,532,464,532,2964,3004,8932,532,1460,532,464,528,468,528,468,528,464,528,468,528,492,
  512,484,496,496,500,1488,528,468,528,468,532,464,532,464,528,1460,532,1456,532,464,532,1460,528,1464,528,
  1460,528,1484,456,1536,500,1488,528,1464,528,1460,532,464,532,464,532,464,528,1460,532,1460,528,1460,528,
  472,524,468,528,492,512,484,452,540,500,1488,528,472,524,468,528,468,528,1460,532,1460,528,468,528,1460,
  528,1464,528,468,524,472,524,492,512,484,452,544,452,544,496,496,524,1464,532,1460,528,1460,532,1460,528
};

// Configurações do sensor de temperatura
const int pinoSensorTemp = 34;  // pino ADC do ESP32
unsigned long tempoAnterior = 0;
unsigned long tempoIntervalo = 120000; // 2 minutos
int enviou = 0;

void setup() {
  Serial.begin(115200);
  irsend.begin();  // Inicializa emissor IR
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.println("Sistema iniciado...");
}

void loop() {
  if ((millis() - tempoAnterior) > tempoIntervalo && enviou == 0) {
    float temp = getTemperatura();
    Serial.print("Temperatura atual: ");
    Serial.println(temp);
    
    if (temp > 26.0) {
      Serial.println("Enviando sinal para ligar o ar condicionado...");
      ligarAr();
      enviou = 1;
    }
    tempoAnterior = millis();
  }

  if ((enviou == 1) && ((millis() - tempoAnterior) > 240000)) { // 4 minutos
    enviou = 0;
    Serial.println("Passaram-se 4 minutos. Voltando ao modo normal.");
  }
}

float getTemperatura() {
  int valorLido = analogRead(pinoSensorTemp);
  float tensao = (valorLido / 4095.0) * 3.3;  // 12 bits ADC e 3.3V ref
  float temperatura = tensao * 100.0;         // 10mV por °C (LM35)
  return temperatura;
}

void ligarAr() {
  irsend.sendRaw(S_pwr, 349, 38); // 38 kHz
  Serial.println("Sinal IR enviado (38 kHz).");
}

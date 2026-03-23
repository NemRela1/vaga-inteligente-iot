/**
 * Projeto: Monitoramento de Vaga Inteligente
 * Descrição: Sistema de detecção com filtro de altura para veículos.
 * Autor: André Lucas Conceição Magalhães
 * GitHub: https://github.com/NemRela1
 * LinkedIn: https://www.linkedin.com/in/lucas-magalh%C3%A3es-348936222/
 * Data: 23/03/2026
 */

#include <Arduino.h>

const int PIN_SENSOR      = A5;
const int LED_STATUS_FREE = A0;
const int LED_STATUS_BUSY = A1;

// --- CONFIGURAÇÕES DE ENGENHARIA ---
const int ALTURA_INSTALACAO_CM = 250;
const int ALTURA_MINIMA_CARRO  = 100; // Carros de rua têm > 110cm. Abaixo disso, ignoramos.
const int INTERVALO_LEITURA_MS = 500;

void setup() {
  pinMode(LED_STATUS_FREE, OUTPUT);
  pinMode(LED_STATUS_BUSY, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  long distanciaLida = lerDistancia(PIN_SENSOR);

  if (distanciaLida > 5 && distanciaLida < 400) {
    processarVaga(distanciaLida);
  }

  delay(INTERVALO_LEITURA_MS);
}

long lerDistancia(int pino) {
  pinMode(pino, OUTPUT);
  digitalWrite(pino, LOW);
  delayMicroseconds(2);
  digitalWrite(pino, HIGH);
  delayMicroseconds(5);
  digitalWrite(pino, LOW);

  pinMode(pino, INPUT);
  long duracao = pulseIn(pino, HIGH);
  return (duracao / 2) / 29.1;
}

void processarVaga(long leitura) {
  // Cálculo da altura do que está embaixo do sensor
  int alturaDetectada = ALTURA_INSTALACAO_CM - leitura;

  // Lógica inteligente: Só está OCUPADO se a altura for de um carro real (> 100cm)
  bool ocupado = (alturaDetectada >= ALTURA_MINIMA_CARRO);

  digitalWrite(LED_STATUS_BUSY, ocupado);
  digitalWrite(LED_STATUS_FREE, !ocupado);

  // --- LOG ---
  Serial.print(F("Leitura: "));
  Serial.print(leitura);
  Serial.print(F("cm | Altura Objeto: "));
  Serial.print(alturaDetectada);
  Serial.print(F("cm | "));

  if (ocupado) {
    Serial.println(F("STATUS: [ OCUPADO ]"));
  } else if (alturaDetectada > 10) {
    // Se for um objeto baixo (tipo 40cm), ele avisa que ignorou
    Serial.println(F("STATUS: [ LIVRE - Objeto irrelevante ]"));
  } else {
    Serial.println(F("STATUS: [ LIVRE ]"));
  }
}
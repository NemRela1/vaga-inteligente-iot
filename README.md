# 🅿️ Sensor de Vaga Inteligente — Padrão RioMar Aracaju

Projeto de IoT que replica o sistema de sinalização de vagas do Shopping RioMar (Aracaju/SE). O foco é precisão na detecção e eliminação de falsos positivos (objetos baixos). A próxima etapa de evolução (V2.0) será a migração para um sistema de monitoramento via IA e Visão Computacional, permitindo que uma única câmera gerencie múltiplas vagas simultaneamente.

### 🛠️ Hardware
- 1x Arduino Uno
- 1x Sensor Ultrassônico (3 pinos)
- 1x LED Verde (Vaga Livre)
- 1x LED Vermelho (Vaga Ocupada)
- 2x Resistores 220Ω

### 🔌 Pinagem
- **Sensor (SIG):** A5
- **LED Verde:** A0
- **LED Vermelho:** A1

### ⚙️ Lógica de Funcionamento
O sensor é instalado a **2,50m** do chão. A lógica processa a ocupação da seguinte forma:
`Altura_Veiculo = 250cm - Leitura_Sensor`

Se `Altura_Veiculo >= 100cm` -> **STATUS: OCUPADO**
Caso contrário -> **STATUS: LIVRE**

### 📐 Esquema Elétrico e Conexões

<div>
  <img src="esquema_eletrico.png" alt="Esquema Elétrico e Conexões do Sensor de Vaga" width="500px">
  <br>
</div>

---
*Link do Projeto no Tinkercad:* [Acessar Simulação](https://www.tinkercad.com/things/3J80CqUbDfA-monitoramento-de-vaga)

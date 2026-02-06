# ⏱️ Pomodoro Timer – Sistemas Embarcados (ATmega328P)

Projeto desenvolvido como **mini projeto da capacitação em Sistemas Embarcados**, utilizando o microcontrolador **ATmega328P** e programação **bare-metal em C**, com foco na aplicação prática dos principais periféricos estudados.

---

## Objetivo
Implementar um **temporizador Pomodoro**, aplicando conceitos fundamentais de:
- GPIO
- Timers
- Interrupções externas
- PWM

O projeto simula um problema real do dia a dia: **controle de tempo para estudo e descanso**.

---

## ⚙️ Funcionamento do Sistema

O sistema é baseado em uma **máquina de estados**, com dois modos principais:

### 🔵 Modo Estudo (25 segundos)
- LED verde ligado
- Contagem de tempo realizada pelo **Timer0**
- Ao final do tempo, ocorre a transição automática para a pausa

### 🔴 Modo Pausa (5 segundos)
- LED vermelho piscando a cada 500 ms
- Ao entrar e sair da pausa, um **buzzer é acionado por PWM**
- Após 5 segundos, o sistema retorna ao modo estudo

### 🔘 Botão (INT0)
- Permite **reiniciar o ciclo Pomodoro** a qualquer momento
- Reseta o estado, os contadores e desliga o buzzer

---

## 🧩 Periféricos Utilizados
- **GPIO**: LEDs, botão e buzzer  
- **Timer0 (CTC)**: base de tempo de 10 ms  
- **Interrupção Externa (INT0)**: controle por botão  
- **Timer1 (PWM)**: geração do sinal sonoro do buzzer  



---

## 🛠️ Componentes Utilizados
- ATmega328P  
- LED verde  
- LED vermelho  
- Push button  
- Buzzer  
- Resistores de 220Ω  

---

## 🖥️ Simulação
O projeto foi simulado utilizando o **SimulIDE**, com clock configurado em **16 MHz**, respeitando o mapeamento correto dos pinos do ATmega328P.

---

## Link para Demonstração
[▶️ Assistir à demonstração do projeto no YouTube](https://youtu.be/_ANSv4BRU-Q?si=m8k2XDc28e9OJqug)





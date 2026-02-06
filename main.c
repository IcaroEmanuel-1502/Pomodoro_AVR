#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>

#define BUZZER_PIN PB2


#define ESTADO_ESTUDO 0
#define ESTADO_PAUSA  1


void buzzer_on(void);
void buzzer_off(void);

// Variáveis globais
volatile uint8_t estado_atual = ESTADO_ESTUDO;
volatile uint16_t contador_tempo = 0;   // base de 10 ms
volatile uint16_t contador_blink = 0;
volatile uint8_t buzzer_ativo = 0;


// Interrupção externa acionada pelo Botão no qual reiniciara o sistema
ISR(INT0_vect) {
	
	estado_atual = ESTADO_ESTUDO;
	contador_tempo = 0;
	contador_blink = 0;

	PORTB |= (1 << PB0);    // LED verde ligado
	PORTB &= ~(1 << PB1);   // LED vermelho desligado

	buzzer_off();           // garante que o buzzer fique desligado
	buzzer_ativo = 0;
}

// Interupção do Timer0 configurado em modo CTC
ISR(TIMER0_COMPA_vect) {
	contador_tempo++;

	//  ESTUDO (25s) 
	if (estado_atual == ESTADO_ESTUDO) {

		if (contador_tempo >= 2500) { // 25 segundos
			estado_atual = ESTADO_PAUSA;
			contador_tempo = 0;
			contador_blink = 0;

			PORTB &= ~(1 << PB0); // apaga LED verde
			//buzzer ativo inidica a transição
			buzzer_on();
			buzzer_ativo = 1;
		}
	}

	// -------- PAUSA (5s) --------
	else {
		contador_blink++;
		if (contador_blink >= 50) { // 500 ms
			PORTB ^= (1 << PB1);   // pisca LED vermelho
			contador_blink = 0;
		}

		if (contador_tempo >= 500) { // 5 segundos
			estado_atual = ESTADO_ESTUDO;
			contador_tempo = 0;

			PORTB |= (1 << PB0);   // liga LED verde
			PORTB &= ~(1 << PB1);  // apaga vermelho

			buzzer_on();
			buzzer_ativo = 1;
		}
	}

	// Controle do tempo do Buzzer
	if (buzzer_ativo && contador_tempo >= 30) { // 30 x 10 ms
		buzzer_off();
		buzzer_ativo = 0;
	}
}

// Liga o buzzer utilizando PWM
void buzzer_on(void) {
	TCCR1A |= (1 << COM1B1); // habilita PWM no OC1B
	OCR1B = 128;             // 50% duty cycle
}

//Desligamento do PWM para que não ocorra ruidos
void buzzer_off(void) {
	OCR1B = 0;
	TCCR1A &= ~(1 << COM1B1); 
}


int main(void) {

	//Configura os pinos de saida
	
	DDRB |= (1 << PB0) | (1 << PB1) | (1 << BUZZER_PIN);
	PORTB |= (1 << PB0); // inicia em modo estudo

	DDRD &= ~(1 << PD2);
	PORTD |= (1 << PD2); // pull-up interno no botão

	// Interrupção externa INT0
	
	EICRA |= (1 << ISC01); // borda de descida
	EIMSK |= (1 << INT0);

	// Timer0 – CTC – 10 ms
	TCCR0A |= (1 << WGM01);
	TCCR0B |= (1 << CS02) | (1 << CS00); // prescaler 1024
	OCR0A = 155;
	TIMSK0 |= (1 << OCIE0A);

	// Timer1 – PWM buzzer (OC1B – PB2)
	
	TCCR1A |= (1 << WGM10);              
	TCCR1B |= (1 << WGM12) | (1 << CS11); // prescaler 8
	OCR1B = 0;
	
	// habilita interrupções

	sei(); 
	
	// sistema totalmente controlado por interrupções

	while (1) {
	}
}


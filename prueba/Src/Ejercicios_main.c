

//
//          ||										||
//			||										||
//			||			REPASOS Y EJEMPLOS			||
//			||										||
//			||										||
//


#include <stdint.h>
#include <stm32f4xx.h>



//--------------------------DEFINICION DE VARIABLES  -------------------------

uint8_t numero1 = 13;		// Variables globales
uint8_t numero2 = 42;
uint8_t numero3 = 0;
uint8_t numero4 = 0;
uint8_t optionCalc = 0;
uint8_t resultados = 0;

uint8_t dummy_8bit = 123;
uint16_t dummy_16bit = 1256;
uint32_t dummy_32bit = 145678;

uint8_t dummy_16bit_dec = 32;
uint8_t dummy_16bit_hex = 0x20;
uint8_t dummy_16bit_bin = 0b10000000;

uint16_t Overflow_demo = 0;




enum {						// Darle un numero a una variable
	suma = 0,
	resta = 1,
	multiplicacion = 2,
	division,
	modulo
};

//----------------------------- CABECERAS DE FUNCIONES  --------------------

void FuncionCalcular (void);						//significa que usa variables globales
void FuncionCalcular1 (uint8_t x, uint8_t y, uint8_t r);
uint8_t FuncionCalcular2 (void);
uint8_t FuncionCalcular3 (uint8_t x, uint8_t y, uint8_t r);

void Suma(uint8_t x, uint8_t y);
void Resta(uint8_t x, uint8_t y);
void Multiplicacion(uint8_t x, uint8_t y);				// esa variable de adentro son mudas no se necesutan definir
void Division(uint8_t x, uint8_t y);
void Modulo(uint8_t x, uint8_t y);


//--------------------------------- MAIN -----------------------------------

int main(void)
{

	dummy_16bit = 123;
	dummy_32bit = 12345;
	dummy_32bit = 12345678;

	dummy_16bit_dec = 32;
	dummy_16bit_hex = 0x20;
	dummy_16bit_bin = 0b10000000;

	dummy_16bit_bin = dummy_16bit_bin <<4;
	dummy_16bit_bin = dummy_16bit_bin >>5; 		//

	dummy_8bit = 255;
	dummy_16bit = 255;
	dummy_32bit = 255;

	Overflow_demo = dummy_16bit +1;
	Overflow_demo = Overflow_demo +1;


	/* Activando la señal de reloj */
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

	/* configurando el pin A5 como salida */
	GPIOA->MODER |= (0b01 << GPIO_MODER_MODE5_Pos);

	/* configurando el pin A5 como salida push-pull */
	GPIOA->OTYPER &= ~(GPIO_OTYPER_OT5);

	/* configuramos la velocidad como fast */
	GPIOA->OSPEEDR |= (0b10 << GPIO_OSPEEDR_OSPEED5_Pos);

	/* Encendemos el LED */
	GPIOA->ODR |= GPIO_ODR_OD5;



	while(1){

//		numero1 = 55;			//renombrar variable
//		numero2 = 42;
//		FuncionCalcular ();   // aqui llamamos la funcion en el valor
//		optionCalc ++;
//
//		numero4 = 5;  // numero 4
//		numero1 &= 1;




	}
}
//------------------------------- DEFINICION DE FUNCIONES -------------------

void FuncionCalcular (void){

	switch(optionCalc){
	case suma:{
		Suma(numero1,numero2);
		break;
	}
	case resta:{
		Resta(numero1,numero3);
		break;
	}
	case multiplicacion:{
		Multiplicacion(numero1,numero4);
		break;
	}
	case division:{
		Division(numero3,numero2);
		break;
	}
	case modulo:{
		Modulo(numero4,numero3);
		break;
	}
	}

}

//	uint8_t varlocal = 0; 				 // Variable local
//
//	switch(optionCalc){
//	case 0:{
//		resultados = numero1 + numero2;
//		break;
//	}
//	case 1:{
//		resultados = numero1 - numero2;
//		break;
//	}
//	case 2:{
//		resultados = numero1 * numero2;
//		break;
//	}
//	case 3:{
//		resultados = numero1 / numero2;
//		break;
//	}
//	case 4:{
//		resultados = numero1 % numero2;
//		break;
//	}
//	}





void Suma(uint8_t x, uint8_t y){
	resultados = x + y;
}
void Resta(uint8_t x, uint8_t y){
	resultados = x - y;
}
void Multiplicacion(uint8_t x, uint8_t y){
	resultados = x * y;
}
void Division(uint8_t x, uint8_t y){
	resultados = x / y;
}

void Modulo(uint8_t x, uint8_t y){
	resultados = x % y;
}


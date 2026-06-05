
#include <stdint.h>
#include <stm32f4xx.h>



/* ===================== VARIABLES GLOBALES ============================ */



/* ==================  DEFINICION DE CABECERAS  =========================*/
void Activacion_Pines (void);
void Config_Timers (void);
void Init_Exti(void);
void TIM2_IRQHandler(void);
void EXTI1_IRQHandler(void);

/* =======================     MAIN	    ================================*/

int main (void){

	while(1){
	}
	return 0;
}


/* ==================  DEFINICION DE FUNCIONES  =========================*/


void Activacion_Pines (void){

	/* Señal de reloj*/
	RCC->AHB1ENR &= ~RCC_AHB1ENR_GPIOAEN;
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;


	/* Configurar PA5, PA6, PA7 y PA8 como salidas */
	GPIOA->MODER &= ~(GPIO_MODER_MODE5 | GPIO_MODER_MODE6 | GPIO_MODER_MODE7 | GPIO_MODER_MODE8);

	/* Configurar PA5, PA6, PA7 y PA8 en modo Output (01) */
	GPIOA->MODER |= (GPIO_MODER_MODE5_0 | GPIO_MODER_MODE6_0 | GPIO_MODER_MODE7_0 | GPIO_MODER_MODE8_0);

	/* Configurar PA5, PA6, PA7 y PA8 como Push-Pull */
	GPIOA->OTYPER &= ~(GPIO_OTYPER_OT5 | GPIO_OTYPER_OT6 | GPIO_OTYPER_OT7 | GPIO_OTYPER_OT8);

	/* Limpiar configuración de velocidad */
	GPIOA->OSPEEDR &= ~(GPIO_OSPEEDER_OSPEEDR5 | GPIO_OSPEEDER_OSPEEDR6 | GPIO_OSPEEDER_OSPEEDR7 | GPIO_OSPEEDER_OSPEEDR8);

	/* Configurar velocidad Fast */
	GPIOA->OSPEEDR |= (GPIO_OSPEEDER_OSPEEDR5_1 | GPIO_OSPEEDER_OSPEEDR6_1 | GPIO_OSPEEDER_OSPEEDR7_1 | GPIO_OSPEEDER_OSPEEDR8_1);

	/* Configurar sin Pull-Up ni Pull-Down */
	GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD5 | GPIO_PUPDR_PUPD6 | GPIO_PUPDR_PUPD7 | GPIO_PUPDR_PUPD8);

	/* Encender PA5, PA6, PA7 y PA8 (poner en HIGH) */
	GPIOA->ODR |= (GPIO_ODR_OD5 | GPIO_ODR_OD6 | GPIO_ODR_OD7 | GPIO_ODR_OD8);

}
void Config_Timers (void){

	RCC->APB1ENR &= ~(RCC_APB1ENR_TIM2EN);			/* Limpiamos la posición TIM2EN */
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;				/* Activamos la señal de reloj */

	TIM2->PSC = (16000-1);   						/* velocidad del micro 16MHs /16K dividido por el PSC*/
	TIM2->ARR = (1000-1);     						/* 10000 kHz / 10000 = 1 segundo */
	TIM2->CNT = 0;

	TIM2->SR &= ~(TIM_SR_UIF);						/* Asegurarse - Limpiamos la bandera de interrupción */

	/* Configuración de la interrupción Update Event */
	TIM2->DIER &= ~(TIM_DIER_UIE);					/* Limpiamos el bit UIE */
	TIM2->DIER |= (TIM_DIER_UIE);					/* Activamos la interrupción */

	__NVIC_EnableIRQ(TIM2_IRQn);

	TIM2 ->CR1 &= ~(TIM_CR1_DIR);					/* Configuramos la direccio Limpiamos la posicion */

	/* Activamos la precarfa de ARR */
	TIM2 ->CR1 &= ~(TIM_CR1_ARPE);					/* limpiamos Precarga */
	TIM2 ->CR1 |= (TIM_CR1_ARPE);					/* Activamos Precarga */

	TIM2 ->CR1 |= (TIM_CR1_CEN);					/* Activamos el contador */

}
void Init_Exti(void)
{
    /* Encender la señal de reloj para el SYSCFG */
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    /* Configurando el mux del EXTI */
    SYSCFG->EXTICR[0] &= ~(SYSCFG_EXTICR1_EXTI1);

    /* Configuramos el EXTI1 para que funcione en el puerto C (pin C1) */
    SYSCFG->EXTICR[0] |= (SYSCFG_EXTICR1_EXTI1_PC);

    /* Configuramos para detectar flancos de bajada en el EXTI1 */
    EXTI->FTSR |= EXTI_FTSR_TR1;

    /* Registramos la interrupción en el NVIC */
    __NVIC_EnableIRQ(EXTI1_IRQn);

    /* Limpiamos la bandera relacionada con el EXTI1 */
    EXTI->PR |= EXTI_PR_PR1;

    /* Activamos la interrupción (IMR) */
    EXTI->IMR |= EXTI_IMR_IM1;
}
void TIM2_IRQHandler(void){

	if(TIM2->SR & TIM_SR_UIF){

		TIM2->SR &= ~(TIM_SR_UIF);

		GPIOA->ODR ^= GPIO_ODR_OD5;   /* PA5 toggle cada 1s */
	}
}
void EXTI1_IRQHandler(void)
{
    if (EXTI->PR & EXTI_PR_PR1){

        /* Limpiamos la bandera relacionada con el EXTI1 */
        EXTI->PR |= EXTI_PR_PR1;

        __NOP();
    }
}







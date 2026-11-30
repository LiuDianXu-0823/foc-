#include "Int_uart.h"


uint8_t int_uart_index;
uint8_t int_uart_buff[UART_MAX_BUFF]={0};
uint32_t int_uart_tick;

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart1.Instance == USART1)
	{

        int_uart_tick = uwTick;
        int_uart_index++;
        HAL_UART_Receive_IT(&huart1, &int_uart_buff[int_uart_index], 1);
	}
}


void uart_proc(void)
{
    // 如果索引为0，说明没数据，直接返回
    if (int_uart_index == 0) return;

    // 超时判断 (100ms)
    if ((uwTick - int_uart_tick) > UART_MAX_TIME)
    {
        printf("uart data:%s\n", int_uart_buff);

 memset(int_uart_buff, 0, int_uart_index);//指向要清空数据的指针 0代表所有字节被设为0  要清空的字节数
        int_uart_index = 0;
        // 将UART接收缓冲区指针重置为接收缓冲区的起始位置
        huart1.pRxBuffPtr = int_uart_buff;//将串口1接收缓冲的句柄指向buffer
    }
}




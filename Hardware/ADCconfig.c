//
// Created by Buer_vakabauta on 2024/10/23.
//
#include "stm32f10x.h"
#include "ADCconfig.h"
#define ADC_GPIO_Pin GPIO_Pin_1
// ADC 编号选择
// 可以是 ADC1/2，如果使用ADC3，中断相关的要改成ADC3的
void Adc_Init()
{
    ADC_InitTypeDef ADC_InitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |RCC_APB2Periph_ADC1, ENABLE );	  //使能ADC1通道时钟
    RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //设置ADC分频因子6 72M/6=12,ADC最大时间不能超过14M
    //设置模拟通道输入引脚
    GPIO_InitStructure.GPIO_Pin = ADC_GPIO_Pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    //ADC1
    ADC_DeInit(ADC1);  //复位ADC1,将外设 ADC1 的全部寄存器重设为缺省值
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//ADC工作模式:ADC1和ADC2工作在独立模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;	//模数转换工作在单通道模式
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	//模数转换工作在单次转换模式
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//转换由软件而不是外部触发启动
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//ADC数据右对齐
    ADC_InitStructure.ADC_NbrOfChannel = 1;	//顺序进行规则转换的ADC通道的数目
    ADC_Init(ADC1, &ADC_InitStructure);	//根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器
    ADC_Cmd(ADC1, ENABLE);	//使能指定的ADC1
    ADC_ResetCalibration(ADC1);	//使能复位校准
    while(ADC_GetResetCalibrationStatus(ADC1));	//等待复位校准结束
    ADC_StartCalibration(ADC1);	 //开启AD校准

    while(ADC_GetCalibrationStatus(ADC1));	 //等待校准结束


}
uint16_t ADC_read()
{
    int t=10;
    int temp=0;
    //设置指定ADC的规则组通道，一个序列，采样时间
    while (t) {
        ADC_RegularChannelConfig(ADC1, 1, 1, ADC_SampleTime_239Cycles5); //角位移传感器通道，保证采样速度，选择最小周期
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);               //使能指定的ADC1的软件转换启动功能
        while (!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));  //等待转换结束}
        temp += ADC_GetConversionValue(ADC1);

        t--;
    }
    return temp/10; 	           //返回最近一次ADC1规则组的转换结果
}
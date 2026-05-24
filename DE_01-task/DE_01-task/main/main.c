#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_system.h"

/*
    ESP_LOGE -> ERROR
    ESP_LOGW -> WARNING  
    ESP_LOGI -> INFO
    ESP_LOGD -> DEBBUGING
*/
#define STACK_SIZE         2048     //tamaño del stack para tareas
#define TASK_PRIORITY_MED  2        //prioridad media

//tag para logging         
static const char* TAG = "PRACTICA UNICA TAREA";

void info_task(void *pvParameters)
{
    while(1)
    {
        ESP_LOGI(TAG, "Unica tarea ejecutandose");
        //suspender la tarea por 1 seg
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}


void app_main(void)
{
    ESP_LOGI(TAG, "Iniciando practica de unica tarea");
    //crear la tarea
    TaskHandle_t  info_task_handle;
    BaseType_t result = xTaskCreate(
        info_task,                  //Funcion de la tarea
        "Tarea Informativa",        //Nombre descriptivo
        STACK_SIZE,                 //Tamaño del stack
        NULL,                       //Parametros
        TASK_PRIORITY_MED,          //prioridad
        &info_task_handle           //handle de la tarea
    );

    if(result != pdPASS)
    {
        ESP_LOGE(TAG, "Error al crear la tarea");
        return;
    }
    ESP_LOGI(TAG, "Tarea creada exitosamente");

    while(1)
    {
        ESP_LOGI(TAG,"Tarea principal ejecutandose ....");
        vTaskDelay(pdMS_TO_TICKS(10000));   //10 seg
    }
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_http_client.h"
#include "esp_timer.h"
#include "wifi.h"

#define SERVER_URL "http://192.168.68.50:5000/predict"
static const char *TAG = "main";

typedef struct {
    const char* nome;
    const uint8_t* start;
    const uint8_t* end;
    int ground_truth;           // 1 se tem pessoa, 0 se não tem
} ImagemEmbutida;

// Declarações das imagens binárias vinculadas no CMake
extern const uint8_t image0_start[] asm("_binary_image0_start"); extern const uint8_t image0_end[] asm("_binary_image0_end");
extern const uint8_t image1_start[] asm("_binary_image1_start"); extern const uint8_t image1_end[] asm("_binary_image1_end");
extern const uint8_t image2_start[] asm("_binary_image2_start"); extern const uint8_t image2_end[] asm("_binary_image2_end");
extern const uint8_t image3_start[] asm("_binary_image3_start"); extern const uint8_t image3_end[] asm("_binary_image3_end");
extern const uint8_t image4_start[] asm("_binary_image4_start"); extern const uint8_t image4_end[] asm("_binary_image4_end");
extern const uint8_t image5_start[] asm("_binary_image5_start"); extern const uint8_t image5_end[] asm("_binary_image5_end");
extern const uint8_t image6_start[] asm("_binary_image6_start"); extern const uint8_t image6_end[] asm("_binary_image6_end");
extern const uint8_t image7_start[] asm("_binary_image7_start"); extern const uint8_t image7_end[] asm("_binary_image7_end");
extern const uint8_t image8_start[] asm("_binary_image8_start"); extern const uint8_t image8_end[] asm("_binary_image8_end");
extern const uint8_t image9_start[] asm("_binary_image9_start"); extern const uint8_t image9_end[] asm("_binary_image9_end");
extern const uint8_t image10_start[] asm("_binary_image10_start"); extern const uint8_t image10_end[] asm("_binary_image10_end");
extern const uint8_t image11_start[] asm("_binary_image11_start"); extern const uint8_t image11_end[] asm("_binary_image11_end");
extern const uint8_t image12_start[] asm("_binary_image12_start"); extern const uint8_t image12_end[] asm("_binary_image12_end");
extern const uint8_t image13_start[] asm("_binary_image13_start"); extern const uint8_t image13_end[] asm("_binary_image13_end");
extern const uint8_t image14_start[] asm("_binary_image14_start"); extern const uint8_t image14_end[] asm("_binary_image14_end");
extern const uint8_t image15_start[] asm("_binary_image15_start"); extern const uint8_t image15_end[] asm("_binary_image15_end");
extern const uint8_t image16_start[] asm("_binary_image16_start"); extern const uint8_t image16_end[] asm("_binary_image16_end");
extern const uint8_t image17_start[] asm("_binary_image17_start"); extern const uint8_t image17_end[] asm("_binary_image17_end");
extern const uint8_t image18_start[] asm("_binary_image18_start"); extern const uint8_t image18_end[] asm("_binary_image18_end");
extern const uint8_t image19_start[] asm("_binary_image19_start"); extern const uint8_t image19_end[] asm("_binary_image19_end");
extern const uint8_t image20_start[] asm("_binary_image20_start"); extern const uint8_t image20_end[] asm("_binary_image20_end");
extern const uint8_t image21_start[] asm("_binary_image21_start"); extern const uint8_t image21_end[] asm("_binary_image21_end");
extern const uint8_t image22_start[] asm("_binary_image22_start"); extern const uint8_t image22_end[] asm("_binary_image22_end");
extern const uint8_t image23_start[] asm("_binary_image23_start"); extern const uint8_t image23_end[] asm("_binary_image23_end");
extern const uint8_t image24_start[] asm("_binary_image24_start"); extern const uint8_t image24_end[] asm("_binary_image24_end");
extern const uint8_t image25_start[] asm("_binary_image25_start"); extern const uint8_t image25_end[] asm("_binary_image25_end");
extern const uint8_t image26_start[] asm("_binary_image26_start"); extern const uint8_t image26_end[] asm("_binary_image26_end");
extern const uint8_t image27_start[] asm("_binary_image27_start"); extern const uint8_t image27_end[] asm("_binary_image27_end");
extern const uint8_t image28_start[] asm("_binary_image28_start"); extern const uint8_t image28_end[] asm("_binary_image28_end");
extern const uint8_t image29_start[] asm("_binary_image29_start"); extern const uint8_t image29_end[] asm("_binary_image29_end");
extern const uint8_t image30_start[] asm("_binary_image30_start"); extern const uint8_t image30_end[] asm("_binary_image30_end");
extern const uint8_t image31_start[] asm("_binary_image31_start"); extern const uint8_t image31_end[] asm("_binary_image31_end");
extern const uint8_t image32_start[] asm("_binary_image32_start"); extern const uint8_t image32_end[] asm("_binary_image32_end");
extern const uint8_t image33_start[] asm("_binary_image33_start"); extern const uint8_t image33_end[] asm("_binary_image33_end");
extern const uint8_t image34_start[] asm("_binary_image34_start"); extern const uint8_t image34_end[] asm("_binary_image34_end");
extern const uint8_t image35_start[] asm("_binary_image35_start"); extern const uint8_t image35_end[] asm("_binary_image35_end");
extern const uint8_t image36_start[] asm("_binary_image36_start"); extern const uint8_t image36_end[] asm("_binary_image36_end");
extern const uint8_t image37_start[] asm("_binary_image37_start"); extern const uint8_t image37_end[] asm("_binary_image37_end");
extern const uint8_t image38_start[] asm("_binary_image38_start"); extern const uint8_t image38_end[] asm("_binary_image38_end");
extern const uint8_t image39_start[] asm("_binary_image39_start"); extern const uint8_t image39_end[] asm("_binary_image39_end");
extern const uint8_t image40_start[] asm("_binary_image40_start"); extern const uint8_t image40_end[] asm("_binary_image40_end");
extern const uint8_t image41_start[] asm("_binary_image41_start"); extern const uint8_t image41_end[] asm("_binary_image41_end");
extern const uint8_t image42_start[] asm("_binary_image42_start"); extern const uint8_t image42_end[] asm("_binary_image42_end");
extern const uint8_t image43_start[] asm("_binary_image43_start"); extern const uint8_t image43_end[] asm("_binary_image43_end");
extern const uint8_t image44_start[] asm("_binary_image44_start"); extern const uint8_t image44_end[] asm("_binary_image44_end");
extern const uint8_t image45_start[] asm("_binary_image45_start"); extern const uint8_t image45_end[] asm("_binary_image45_end");
extern const uint8_t image46_start[] asm("_binary_image46_start"); extern const uint8_t image46_end[] asm("_binary_image46_end");
extern const uint8_t image47_start[] asm("_binary_image47_start"); extern const uint8_t image47_end[] asm("_binary_image47_end");
extern const uint8_t image48_start[] asm("_binary_image48_start"); extern const uint8_t image48_end[] asm("_binary_image48_end");
extern const uint8_t image49_start[] asm("_binary_image49_start"); extern const uint8_t image49_end[] asm("_binary_image49_end");
extern const uint8_t image50_start[] asm("_binary_image50_start"); extern const uint8_t image50_end[] asm("_binary_image50_end");


// Buffer global/estático para armazenar a resposta obtida pelo Event Handler
static char resposta_json[256];
static int resposta_json_len = 0;

// Manipulador de Eventos HTTP: Captura os dados assim que o "perform" os recebe
static esp_err_t http_event_handler(esp_http_client_event_t *evt) {
    switch(evt->event_id) {
        case HTTP_EVENT_ON_DATA:
            // Verifica se os dados recebidos cabem no nosso buffer
            if (resposta_json_len + evt->data_len < sizeof(resposta_json) - 1) {
                memcpy(resposta_json + resposta_json_len, evt->data, evt->data_len);
                resposta_json_len += evt->data_len;
                resposta_json[resposta_json_len] = '\0'; // Garante terminação da string
            }
            break;
        default:
            break;
    }
    return ESP_OK;
}

void enviar_para_nuvem(const char* nome_img, const uint8_t* start, const uint8_t* end, int ground_truth) {
    size_t tamanho = end - start;

    // Reseta o buffer de resposta antes de iniciar a nova requisição
    memset(resposta_json, 0, sizeof(resposta_json));
    resposta_json_len = 0;

    esp_http_client_config_t config = {
        .url = SERVER_URL,
        .method = HTTP_METHOD_POST,
        .timeout_ms = 5000,
        .event_handler = http_event_handler, // Vincula o nosso capturador de dados
    };
    esp_http_client_handle_t client = esp_http_client_init(&config);

    esp_http_client_set_header(client, "Content-Type", "application/octet-stream");
    esp_http_client_set_post_field(client, (const char*)start, tamanho);

    // Início do Cronômetro de Hardware
    int64_t tempo_inicial = esp_timer_get_time();

    esp_err_t err = esp_http_client_perform(client);
    
    int64_t tempo_final = esp_timer_get_time();
    int64_t latency_us = tempo_final - tempo_inicial;

    if (err == ESP_OK) {
        int status_code = esp_http_client_get_status_code(client);

        if (status_code == 200 && resposta_json_len > 0) {
            float person_score = 0.0;
            float no_person_score = 0.0;
            int predicted = 0;

            // Faz o parsing manual direto na string populada pelo Event Handler
            char *p_person = strstr(resposta_json, "\"person_score\":");
            char *p_no_person = strstr(resposta_json, "\"no_person_score\":");
            char *p_pred = strstr(resposta_json, "\"predicted\":");

            if (p_person) sscanf(p_person, "\"person_score\": %f", &person_score);
            if (p_no_person) sscanf(p_no_person, "\"no_person_score\": %f", &no_person_score);
            if (p_pred) sscanf(p_pred, "\"predicted\": %d", &predicted);

            int correct = (predicted == ground_truth) ? 1 : 0;

            uint32_t free_heap = esp_get_free_heap_size();
            uint32_t min_heap = esp_get_minimum_free_heap_size();

            // Imprime no formato exato do CSV desejado
            printf("%lld,%.4f,%.4f,%lu,%lu,%d,%d,%d\n", 
                   latency_us, person_score, no_person_score, free_heap, min_heap, predicted, ground_truth, correct);
        } else {
            // Caso receba status diferente de 200 do servidor
            printf("%lld,0.0000,1.0000,%lu,%lu,-1,%d,0\n", latency_us, esp_get_free_heap_size(), esp_get_minimum_free_heap_size(), ground_truth);
        }
    } else {
        // Falha de rede ou timeout
        printf("%lld,0.0000,1.0000,%lu,%lu,-1,%d,0\n", latency_us, esp_get_free_heap_size(), esp_get_minimum_free_heap_size(), ground_truth);
    }

    esp_http_client_cleanup(client);
}

void cloud_inference_task(void *pvParameters) {
    ESP_LOGI(TAG, "Conectando ao Wi-Fi...");
    ESP_ERROR_CHECK(wifi_init_sta());
    vTaskDelay(pdMS_TO_TICKS(3000)); 

    ImagemEmbutida dataset[] = {
        {"image0",  image0_start,  image0_end,  1},
        {"image1",  image1_start,  image1_end,  0},
        {"image2",  image2_start,  image2_end,  1},
        {"image3",  image3_start,  image3_end,  0},
        {"image4",  image4_start,  image4_end,  1},
        {"image5",  image5_start,  image5_end,  0},
        {"image6",  image6_start,  image6_end,  1},
        {"image7",  image7_start,  image7_end,  0},
        {"image8",  image8_start,  image8_end,  1},
        {"image9",  image9_start,  image9_end,  1},

        {"image10", image10_start, image10_end, 0},
        {"image11", image11_start, image11_end, 0},
        {"image12", image12_start, image12_end, 0},
        {"image13", image13_start, image13_end, 0},
        {"image14", image14_start, image14_end, 0},
        {"image15", image15_start, image15_end, 1},
        {"image16", image16_start, image16_end, 0},
        {"image17", image17_start, image17_end, 1},
        {"image18", image18_start, image18_end, 1},
        {"image19", image19_start, image19_end, 1},

        {"image20", image20_start, image20_end, 1},
        {"image21", image21_start, image21_end, 1},
        {"image22", image22_start, image22_end, 1},
        {"image23", image23_start, image23_end, 1},
        {"image24", image24_start, image24_end, 1},
        {"image25", image25_start, image25_end, 1},
        {"image26", image26_start, image26_end, 1},
        {"image27", image27_start, image27_end, 1},
        {"image28", image28_start, image28_end, 1},
        {"image29", image29_start, image29_end, 1},

        {"image30", image30_start, image30_end, 0},
        {"image31", image31_start, image31_end, 1},
        {"image32", image32_start, image32_end, 1},
        {"image33", image33_start, image33_end, 1},
        {"image34", image34_start, image34_end, 1},
        {"image35", image35_start, image35_end, 1},
        {"image36", image36_start, image36_end, 0},
        {"image37", image37_start, image37_end, 0},
        {"image38", image38_start, image38_end, 0},
        {"image39", image39_start, image39_end, 0},

        {"image40", image40_start, image40_end, 0},
        {"image41", image41_start, image41_end, 0},
        {"image42", image42_start, image42_end, 0},
        {"image43", image43_start, image43_end, 1},
        {"image44", image44_start, image44_end, 1},
        {"image45", image45_start, image45_end, 1},
        {"image46", image46_start, image46_end, 1},
        {"image47", image47_start, image47_end, 1},
        {"image48", image48_start, image48_end, 1},
        {"image49", image49_start, image49_end, 1},

        {"image50", image50_start, image50_end, 1},
    };
    int total_imagens = sizeof(dataset) / sizeof(dataset[0]);

    // Imprime cabeçalho do CSV
    printf("latency_us,person_score,no_person_score,free_heap,min_heap,predicted,ground_truth,correct\n");

    for (int i = 0; i < total_imagens; i++) {
        enviar_para_nuvem(dataset[i].nome, dataset[i].start, dataset[i].end, dataset[i].ground_truth);
        vTaskDelay(pdMS_TO_TICKS(1500)); // Tempo entre as requisições
    }

    ESP_LOGI(TAG, "Processamento de testes via Nuvem finalizado.");
    vTaskDelete(NULL);
}

void app_main(void) {
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    xTaskCreate(&cloud_inference_task, "cloud_inference_task", 8192, NULL, 5, NULL);
}
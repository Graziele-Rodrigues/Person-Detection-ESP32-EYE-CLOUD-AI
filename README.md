# Person-Detection-ESP32-EYE-CLOUD-AI

Detecção de pessoas utilizando um **ESP32-EYE** e **Cloud AI**. Neste projeto, o ESP32 envia imagens para um servidor HTTP, que executa a inferência utilizando o modelo **YOLOv8** e retorna o resultado para o dispositivo.

### `cloud_ai_esp32`

Aplicação desenvolvida com **ESP-IDF** responsável por:

* Conectar o ESP32 à rede Wi-Fi;
* Enviar imagens para o servidor via HTTP;
* Receber a resposta da inferência em formato JSON;
* Medir a latência da comunicação;
* Registrar métricas como uso de memória, predição e acurácia.

Consulte o `README.md` da pasta para instruções de compilação e execução.

### `server_cloud_ai`

Servidor HTTP desenvolvido em **Python/Flask** responsável por:

* Receber imagens enviadas pelo ESP32;
* Executar a inferência utilizando o modelo **YOLOv8n**;
* Retornar a probabilidade de detecção de pessoa em formato JSON.

Consulte o `README.md` da pasta para instruções de instalação e execução.

## Fluxo do sistema

```text
ESP32-EYE
     │
     │ HTTP POST
     ▼
Flask Server
     │
     │ YOLOv8 Inference
     ▼
JSON Response
     │
     ▼
ESP32-EYE
```

## Tecnologias utilizadas

* ESP-IDF
* ESP32-EYE
* Python
* Flask
* Ultralytics YOLOv8
* HTTP REST

## Resultado da inferência

O servidor retorna um JSON semelhante ao exemplo abaixo:

```json
{
    "person_score": 0.9412,
    "no_person_score": 0.0588,
    "predicted": 1
}
```

Onde:

* `person_score`: confiança da detecção de pessoa;
* `no_person_score`: complemento da confiança;
* `predicted`: resultado da classificação (`1` = pessoa, `0` = sem pessoa).

## Licença

Este projeto é disponibilizado para fins acadêmicos e de pesquisa.


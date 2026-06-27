# ESP32 Cloud Inference Client

Este projeto implementa um cliente HTTP utilizando o **ESP-IDF** para enviar imagens embarcadas para um servidor de inferência, receber a predição e registrar métricas de desempenho.

## Requisitos

* ESP-IDF 5.x
* ESP32
* Servidor de inferência em execução (Flask + YOLO)

## Configuração

Antes de compilar o projeto, configure:

* Credenciais da rede Wi-Fi (`SSID` e `PASSWORD`);
* Endereço do servidor (`SERVER_URL`).

Exemplo:

```c
#define SERVER_URL "http://192.168.1.100:5000/predict"
```

## Compilação

```bash
idf.py build
```

## Gravação

```bash
idf.py -p <PORTA_SERIAL> flash monitor
```

Exemplo:

```bash
idf.py -p COM5 flash monitor
```

ou

```bash
idf.py -p /dev/ttyUSB0 flash monitor
```

## Funcionamento

O firmware:

1. Conecta-se à rede Wi-Fi;
2. Carrega um conjunto de imagens embarcadas no firmware;
3. Envia cada imagem para o servidor utilizando HTTP POST;
4. Recebe a resposta em formato JSON;
5. Extrai:

   * `person_score`
   * `no_person_score`
   * `predicted`
6. Mede a latência da requisição utilizando `esp_timer`;
7. Imprime os resultados em formato CSV pela porta serial.

## Saída

O firmware imprime os resultados no formato:

```text
latency_us,person_score,no_person_score,free_heap,min_heap,predicted,ground_truth,correct
```

Exemplo:

```text
82453,0.9823,0.0177,265324,261420,1,1,1
```

## Estrutura

```
.
├── main/
│   ├── main.c
│   ├── wifi.c
│   ├── images/
│   └── ...
├── CMakeLists.txt
├── sdkconfig
└── README.md
```

## Observações

* As imagens são embarcadas no firmware mas podem serem capturas caso queira, basta configurar uma camera.
* As inferências são executadas no servidor remoto.
* O ESP32 é responsável apenas pelo envio das imagens, recebimento das respostas e coleta das métricas de desempenho.

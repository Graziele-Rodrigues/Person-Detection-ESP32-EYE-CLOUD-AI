````markdown
# ESP32 HTTP Inference Server

Este projeto implementa um servidor HTTP utilizando Flask para receber imagens enviadas por um ESP32, executar a detecção de pessoas utilizando o modelo YOLOv8 e retornar o resultado em formato JSON.

## Requisitos

- Python 3.10 ou superior

## Instalação

Crie um ambiente virtual:

```bash
python -m venv venv
````

### Ativar o ambiente virtual

**Windows**

```bash
venv\Scripts\activate
```

**Linux/macOS**

```bash
source venv/bin/activate
```

Instale as dependências:

```bash
pip install -r requirements.txt
```

## Executando o servidor

Inicie o servidor com:

```bash
python app.py
```

O servidor ficará disponível na porta **5000** e acessível na rede local:

```
http://<IP_DO_SERVIDOR>:5000
```

## Endpoint

### `POST /predict`

Recebe uma imagem enviada pelo ESP32 e executa a detecção de pessoas utilizando o modelo **YOLOv8n**.

O endpoint aceita:

* Imagem JPEG;
* Matriz de bytes em escala de cinza (96 × 96).

### Resposta

Exemplo de resposta:

```json
{
    "person_score": 0.9345,
    "no_person_score": 0.0655,
    "predicted": 1
}
```

Onde:

* `person_score`: confiança da detecção de pessoa;
* `no_person_score`: complemento da confiança;
* `predicted`:

  * `1` → pessoa detectada;
  * `0` → nenhuma pessoa detectada.

## Estrutura do projeto

```
.
├── app.py
├── requirements.txt
├── images/
└── README.md
```

## Observações

* O modelo `yolov8n.pt` é carregado automaticamente na inicialização do servidor.
* O servidor escuta em `0.0.0.0:5000`, permitindo conexões de dispositivos na mesma rede local, como o ESP32.

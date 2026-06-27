import os
import traceback
from flask import Flask, request, jsonify
from PIL import Image
import io
# Se for usar YOLO:
from ultralytics import YOLO

app = Flask(__name__)

# Configurações de pastas
UPLOAD_FOLDER = 'images'
os.makedirs(UPLOAD_FOLDER, exist_ok=True)

# Carrega o modelo uma única vez ao iniciar o servidor
# 'yolov8n.pt' é o modelo Nano da YOLO para detecção de objetos
try:
    model = YOLO("yolov8n.pt")  
except Exception as e:
    print(f"Erro ao carregar o modelo: {e}")
    model = None

import numpy as np

@app.route('/predict', methods=['POST'])
def predict():
    try:
        image_bytes = request.data
        if not image_bytes:
            return jsonify({"error": "Nenhum dado recebido"}), 400

        # Converte a matriz estática bruta (96x96 Grayscale) do TF Micro
        try:
            img_array = np.frombuffer(image_bytes, dtype=np.uint8).reshape((96, 96))
            image = Image.fromarray(img_array).convert("RGB")
        except ValueError:
            image = Image.open(io.BytesIO(image_bytes)).convert("RGB")

        results = model(image)
        
        max_person_conf = 0.0
        for result in results:
            for box in result.boxes:
                if int(box.cls[0]) == 0:  # Classe 0 é Pessoa
                    conf = float(box.conf[0])
                    if conf > max_person_conf:
                        max_person_conf = conf

        person_score = max_person_conf
        no_person_score = 1.0 - person_score
        predicted = 1 if person_score > 0.5 else 0

        # JSON enxuto contendo apenas os dados brutos necessários
        return jsonify({
            "person_score": round(person_score, 4),
            "no_person_score": round(no_person_score, 4),
            "predicted": predicted
        }), 200

    except Exception as e:
        #traceback.print_exc()
        return jsonify({"error": str(e)}), 500      

if __name__ == '__main__':
    # Roda o servidor acessível na rede local (importante para o ESP32 conseguir conectar)
    app.run(host='0.0.0.0', port=5000, debug=True)
from flask import Flask, request, jsonify
import joblib
import numpy as np

# Load model and label encoder
model = joblib.load("handglove_model.pkl")
le = joblib.load("label_encoder.pkl")

app = Flask(__name__)

@app.route("/predict", methods=["POST"])
def predict():
    try:
        data = request.json["data"]  # list from ESP32
        arr = np.array(data).reshape(1, -1)

        prediction = model.predict(arr)
        gesture = le.inverse_transform(prediction)[0]

        return jsonify({"gesture": gesture})

    except Exception as e:
        return jsonify({"error": str(e)})

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)
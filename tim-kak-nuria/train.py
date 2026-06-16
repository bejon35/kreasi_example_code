import spidev
import csv
import time
import os
import pandas as pd

from datetime import datetime
from sklearn.tree import DecisionTreeClassifier
from sklearn.model_selection import train_test_split

# ==========================
# SPI MCP3008
# ==========================

spi = spidev.SpiDev()
spi.open(0, 0)
spi.max_speed_hz = 1350000


def read_adc(channel):
    adc = spi.xfer2([1, (8 + channel) << 4, 0])
    value = ((adc[1] & 3) << 8) + adc[2]
    return value


# ==========================
# BUAT CSV
# ==========================

if not os.path.exists("gsr_dataset.csv"):

    with open("gsr_dataset.csv", "w", newline="") as file:

        writer = csv.writer(file)

        writer.writerow([
            "timestamp",
            "gsr",
            "label"
        ])


# ==========================
# KUMPULKAN DATA
# ==========================

print("Mengumpulkan data...")

for i in range(20):

    gsr = read_adc(0)

    # Label otomatis contoh
    if gsr > 600:
        label = "stres"
    else:
        label = "tenang"

    with open("gsr_dataset.csv", "a", newline="") as file:

        writer = csv.writer(file)

        writer.writerow([
            datetime.now(),
            gsr,
            label
        ])

    print(f"GSR={gsr} Label={label}")

    time.sleep(1)


# ==========================
# LOAD DATASET
# ==========================

data = pd.read_csv("gsr_dataset.csv")

# ==========================
# CLEANING
# ==========================

data.dropna(inplace=True)
data.drop_duplicates(inplace=True)

# ==========================
# ENCODING
# ==========================

data["label"] = data["label"].map({
    "tenang": 0,
    "stres": 1
})

# ==========================
# TRAINING
# ==========================

X = data[["gsr"]]
y = data["label"]

X_train, X_test, y_train, y_test = train_test_split(
    X,
    y,
    test_size=0.2,
    random_state=42
)

model = DecisionTreeClassifier()

model.fit(X_train, y_train)

print("\nModel selesai dilatih\n")

# ==========================
# PREDIKSI REALTIME
# ==========================

while True:

    gsr = read_adc(0)

    prediksi = model.predict([[gsr]])[0]

    if prediksi == 1:
        kondisi = "STRES"
    else:
        kondisi = "TENANG"

    print(
        f"GSR={gsr} | Prediksi={kondisi}"
    )

    time.sleep(1)
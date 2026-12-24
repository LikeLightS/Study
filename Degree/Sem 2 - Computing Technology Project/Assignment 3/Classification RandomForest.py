# ===== Import Libraries =====
import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import classification_report, confusion_matrix
import matplotlib.pyplot as plt

# ===== Declaration =====
df_quality = pd.read_csv("daily_quality.csv") # Air quality data
df_weather = pd.read_csv("daily_weather.csv") # Weather data

def pm25_label(value):
    if value > 100:
        return "High"
    elif value > 50:
        return "Mediocre"
    else:
        return "Low"
    
# Create pm2.5 label
df_quality["pm2_5_label"] = df_quality["pm2_5"].apply(pm25_label)

# Merge quality and weather together
df = pd.merge(df_quality, df_weather, on=["date", "state"], how="inner")

# Create tomorrow_label, to predict todays label using yesterday label
df["tomorrow_label"] = df["pm2_5_label"].shift(-1)
df.dropna(inplace=True)  # Drop the last row (don't have tommorrow data)

# Seperate by state
for state in df["state"].unique():
    state_df = df[df["state"] == state].copy()
    # Column used for prediction
    feature_cols = [
        "pm2_5", 
        "temperature", 
        "total_precipitation", 
        "wind_speed", 
        "pressure"
    ]

    # Split data for training
    x = state_df[feature_cols]
    y = state_df["tomorrow_label"]
    x_train, x_test, y_train, y_test = train_test_split(x, y, test_size=0.2, shuffle=False)

    # Train model
    model = RandomForestClassifier(n_estimators=100, random_state=42)
    model.fit(x_train, y_train)

    # Predict and display statistic
    y_pred = model.predict(x_test)
    print(classification_report(y_test, y_pred))

    # Predict tmr
    latest = state_df[feature_cols].iloc[-1:]
    predicted_label = model.predict(latest)[0]
    predicted_probs = model.predict_proba(latest)

    # Tmr predicted output
    formated_probs = { # Format the "predicted_probs"
        label: round(float(prob), 4)
        for label, prob in zip(model.classes_, predicted_probs[0])
    }
    print(f"{state} Prediction:", predicted_label)
    print("Class probabilities:", formated_probs)
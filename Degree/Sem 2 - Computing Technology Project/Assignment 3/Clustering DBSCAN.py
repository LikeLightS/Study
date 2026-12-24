# ===== Import Libraries =====
import pandas as pd
from sklearn.preprocessing import StandardScaler
from sklearn.cluster import DBSCAN
import matplotlib.pyplot as plt

# ===== Declaration =====
df_quality = pd.read_csv("daily_quality.csv") # Air quality data
df_weather = pd.read_csv("daily_weather.csv") # Weather data

# pm difference
df_quality["pm_diff"] = df_quality["pm2_5"] - df_quality["pm2_5"].shift(1)

# pm percentage changes
df_quality["pm_pct_change"] = (df_quality["pm2_5"] - df_quality["pm2_5"].shift(1)) / df_quality["pm2_5"].shift(1)

# 7 day MA mean
df_quality["pm_7ma"] = df_quality["pm2_5"].rolling(7).mean()

# 7 days standard deviation
df_quality["pm_std_7"] = df_quality["pm2_5"].rolling(7).std()

# Merge quality and weather together
df = pd.merge(df_quality, df_weather, on=["date", "state"], how="inner")

# Loop per state
for state in df["state"].unique():
    state_df = df[df["state"] == state].copy()

    # Remove NA
    features = state_df[[
        "pm2_5", "pm_diff", "pm_pct_change", "pm_7ma", "pm_std_7",
        "temperature", "total_precipitation", "wind_speed", "pressure"
    ]].dropna()


    # Scale feature
    X_scaled = StandardScaler().fit_transform(features)

    # Cluster using DBSCAN
    labels = DBSCAN(eps=0.8, min_samples=5).fit_predict(X_scaled)

    # Add cluster, date and state column
    features["cluster"] = labels
    features["date"] = state_df.loc[features.index, "date"].values
    features["state"] = state_df.loc[features.index, "state"].values

    # Plot the spikes
    spikes = features[features["cluster"] == -1]

    features["date"] = df.loc[features.index, "date"].values

    plt.figure(figsize=(10,4))
    plt.plot(features["date"], features["pm2_5"], label="PM2.5")
    plt.scatter(spikes["date"], spikes["pm2_5"], color="red", label="Detected Spike")
    for i, row in spikes.iterrows():
        plt.text(row["date"], row["pm2_5"], f"{row['pm2_5']:.1f}", fontsize=8, color='red', rotation=45)
    plt.legend()
    plt.title("PM2.5 Spikes Detected by DBSCAN")
    plt.xticks(rotation=45)
    plt.tight_layout()
    plt.show()

    # Code for 1 month
    # # Start of 1-month
    # start_date = latest_date - pd.Timedelta(days=30)

    # # Filter only the last month's data
    # features_last_month = features[(features["date"] >= start_date) & (features["date"] <= latest_date)]
    # spikes_last_month = spikes[(spikes["date"] >= start_date) & (spikes["date"] <= latest_date)]

    # # Plotting
    # plt.figure(figsize=(10,4))
    # plt.plot(features_last_month["date"], features_last_month["pm2_5"], label="PM2.5")
    # plt.scatter(spikes_last_month["date"], spikes_last_month["pm2_5"], color="red", label="Detected Spike")

    # for i, row in spikes_last_month.iterrows():
    #     plt.text(row["date"], row["pm2_5"], f"{row['pm2_5']:.1f}", fontsize=8, color='red', rotation=45)

    # plt.legend()
    # plt.title("PM2.5 Spikes Detected by DBSCAN (Last 30 Days)")
    # plt.xticks(rotation=45)
    # plt.tight_layout()
    # plt.show()

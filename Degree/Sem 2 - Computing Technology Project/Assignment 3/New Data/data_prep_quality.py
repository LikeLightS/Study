import pandas as pd
import glob
import os

# Revert AQI into pm2.5
def aqi_to_pm25(aqi):
    breakpoints = [
        (0, 50, 0.0, 12.0),
        (51, 100, 12.1, 35.4),
        (101, 150, 35.5, 55.4),
        (151, 200, 55.5, 150.4),
        (201, 300, 150.5, 250.4),
        (301, 500, 250.5, 500.4),
    ]
    
    for I_lo, I_hi, C_lo, C_hi in breakpoints:
        if I_lo <= aqi <= I_hi:
            pm25 = ((aqi - I_lo) * (C_hi - C_lo)) / (I_hi - I_lo) + C_lo
            return round(pm25, 1)

# Gather all csv file path together
base_dir = os.path.dirname(os.path.abspath(__file__))
file_path = [f for f in glob.glob(os.path.join(base_dir, "*.csv")) if os.path.basename(f).startswith("quality")]
all_df = [] # Store all df together

# Add "state" column for each csv
for file in file_path:
    df = pd.read_csv(file)
    print(file)

    df = df.drop(["no2_paqi","o3_paqi","pm10_paqi"], axis=1)

    # Create "state" column and fill with file name's state name
    state_name = os.path.splitext(os.path.basename(file).split("_")[1])[0]
    df["state"] = state_name

    # Store df
    all_df.append(df)

# Combine the df together
combined_df = pd.concat(all_df, ignore_index=True)

# Rename column
combined_df = combined_df.rename(columns={
    "datetime" : "date",
    "pm2_5_paqi" : "pm25",
    "paqi" : "aqi"
})

# Find pm2.5 value using AQI
combined_df["pm25"] = combined_df["pm25"].apply(aqi_to_pm25)

# Aggregate hourly data into daily data
combined_df["date"] = pd.to_datetime(combined_df["date"])
quality_col = combined_df.select_dtypes(include="number").columns.tolist()
daily_df = combined_df.groupby([combined_df["date"].dt.date, "state"])[quality_col].mean().reset_index()

# Remove data before 2022-01-01 and date after 2025-05-14
daily_df["date"] = pd.to_datetime(daily_df["date"])
start_date = pd.to_datetime("2022-01-01", format="%Y-%m-%d")
end_date = pd.to_datetime("2025-05-14", format="%Y-%m-%d")
daily_df = daily_df[(daily_df["date"] >= start_date) & (daily_df["date"] <= end_date)]

# Format to 2 decimal places
daily_df = daily_df.round(2)

# Download the new csv
download_path = os.path.join(base_dir, "daily_quality.csv")
daily_df.to_csv(download_path, index=False)


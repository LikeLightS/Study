import pandas as pd
import glob
import os

# Gather all csv file path together
base_dir = os.path.dirname(os.path.abspath(__file__))
file_path = [f for f in glob.glob(os.path.join(base_dir, "*.csv")) if os.path.basename(f).startswith("weather")]
all_df = [] # Store all df together

# Add "state" column for each csv
for file in file_path:
    df = pd.read_csv(file)

    # Remove unwanted columns
    df = df.drop(["tmin", "tmax", "snow", "wdir", "wpgt", "tsun"], axis=1)

    # Create "state" column and fill with file name's state name
    state_name = os.path.splitext(os.path.basename(file).split("_")[1])[0]
    df["state"] = state_name

    # Store df
    all_df.append(df)

# Combine the df together
combined_df = pd.concat(all_df, ignore_index=True)

# Corrects date format
combined_df["date"] = pd.to_datetime(combined_df["date"])

# Rename column
combined_df = combined_df.rename(columns={
    "tavg" : "temperature",
    "prcp" : "total_precipitation",
    "wspd" : "wind_speed",
    "pres" : "pressure"
})

# Download the new csv
download_path = os.path.join(base_dir, "daily_weather.csv")
combined_df.to_csv(download_path, index=False)
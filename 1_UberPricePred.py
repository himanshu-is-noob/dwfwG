import pandas as pd, numpy as np, seaborn as sns, matplotlib.pyplot as plt
from sklearn.model_selection import train_test_split
from sklearn.linear_model import LinearRegression
from sklearn.ensemble import RandomForestRegressor
from sklearn.metrics import r2_score, mean_absolute_error, mean_squared_error
from math import radians, sin, cos, sqrt, atan2
import warnings; warnings.filterwarnings('ignore')

# 1️⃣ Load & Preprocess
df = pd.read_csv('uber.csv')
df.dropna(inplace=True)
df['pickup_datetime'] = pd.to_datetime(df['pickup_datetime'])

# Haversine distance
def haversine(lat1, lon1, lat2, lon2):
    R = 6371
    lat1, lon1, lat2, lon2 = map(np.radians, [lat1, lon1, lat2, lon2])
    return 2*R*np.arcsin(np.sqrt(np.sin((lat2-lat1)/2)**2 + np.cos(lat1)*np.cos(lat2)*np.sin((lon2-lon1)/2)**2))

df['distance_km'] = haversine(df['pickup_latitude'], df['pickup_longitude'],
                              df['dropoff_latitude'], df['dropoff_longitude'])
df['hour'] = df['pickup_datetime'].dt.hour
df['day'] = df['pickup_datetime'].dt.day
df['month'] = df['pickup_datetime'].dt.month

# 2️⃣ Remove outliers
df = df[(df['fare_amount'] > 0) & (df['fare_amount'] <= 100) &
        (df['distance_km'] > 0) & (df['distance_km'] <= 100) &
        (df['passenger_count'].between(1, 6))]
nyc_lat, nyc_lon = (40.5, 41.0), (-74.5, -73.5)
df = df[(df['pickup_latitude'].between(*nyc_lat)) & (df['dropoff_latitude'].between(*nyc_lat)) &
        (df['pickup_longitude'].between(*nyc_lon)) & (df['dropoff_longitude'].between(*nyc_lon))]

# 3️⃣ Correlation
plt.figure(figsize=(6,4))
sns.heatmap(df[['fare_amount','distance_km','passenger_count','hour','day','month']].corr(),
            annot=True, cmap='coolwarm')
plt.title("Correlation Heatmap")
plt.show()

# 4️⃣ Train Models
X = df[['distance_km','passenger_count','hour','day','month']]
y = df['fare_amount']
X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)

lr = LinearRegression().fit(X_train, y_train)
rf = RandomForestRegressor(n_estimators=100, random_state=42).fit(X_train, y_train)

# 5️⃣ Evaluate
def evaluate(model, name):
    pred = model.predict(X_test)
    print(f"\n{name} Results:")
    print(f"R²: {r2_score(y_test, pred):.3f}")
    print(f"MAE: {mean_absolute_error(y_test, pred):.3f}")
    print(f"RMSE: {np.sqrt(mean_squared_error(y_test, pred)):.3f}")

evaluate(lr, "Linear Regression")
evaluate(rf, "Random Forest Regression")

# Compare
models = ["Linear Regression", "Random Forest"]
r2s = [r2_score(y_test, lr.predict(X_test)), r2_score(y_test, rf.predict(X_test))]
plt.bar(models, r2s, color=['skyblue','orange'])
plt.title("R² Score Comparison")
plt.ylabel("R²")
plt.show()

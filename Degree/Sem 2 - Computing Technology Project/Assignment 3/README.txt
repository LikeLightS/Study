This project is a website for visualizing and predicting PM2.5 and AQI data using machine learning models, such as CatBoost and RandomForest Classification, with frontend built using React.js.

If you haven't already:
 - Extract the "ajportal" out of the folder
 - Open ajportal folder using Visual Studio Code

====================
1. Prerequisites
====================
Make sure the following tools are installed:
 - Python 3.8+ (https://www.python.org/downloads/)
 - Node.js (https://nodejs.org/en/download)

====================
2. Backend Setup
====================
a. Create a virtual environment:
On Visual Studio Code command line, run:

	python -m venv {name} (Replaced name with any name you want)
	{name}\Scripts\activate (Replaced name with the name you chose)

b. Install backend packages

	pip install uvicorn fastapi pandas scikit-learn catboost httpx

c. Run the FastAPI server:

	uvicorn main:app --reload

- The API will run at http://127.0.0.1:8000

====================
3. Frontend Setup
====================
Open another terminal in Visual Studio Code:
a. Navigate to frontend directory "app":
    cd app

b. Install frontend dependencies:
    npm install

c. Start the React app:
    npm run dev

- The React can be open at: http://localhost:3000

====================
4. API Endpoints (Example)
====================
a. CatBoost Predictions:
	
	GET http://127.0.0.1:8000/api/train-catboost?days=3

b. RandomForest Classification:

	GET http://127.0.0.1:8000/api/train-classfication


from fastapi import FastAPI, Request, Form
from fastapi.responses import HTMLResponse, RedirectResponse
from fastapi.templating import Jinja2Templates

app = FastAPI()
templates = Jinja2Templates(directory="templates")
items = []

@app.get("/", response_class=HTMLResponse)
def read_root(request: Request):
    return templates.TemplateResponse("index.html",{"request":request, "items": items})

@app.post("/add")
def add_item(request: Request, item: str = Form(...)):
    items.append(item)
    return RedirectResponse("/", status_code=303)
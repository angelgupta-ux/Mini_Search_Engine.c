from flask import Flask, request, render_template
import os

app = Flask(__name__)
UPLOAD_FOLDER = 'uploads'

@app.route('/')
def home():
    return render_template('index.html')

@app.route('/upload', methods=['POST'])
def upload():
    files = request.files.getlist('files')
    
    for file in files:
        if file.filename != "":
            file.save(os.path.join(UPLOAD_FOLDER, file.filename))
    
    return render_template('index.html', result="Files uploaded successfully!")

@app.route('/search', methods=['POST'])
def search():
    query = request.form['query']

    # Run C program
    os.system(f"./search {query}")

    # Read result
    with open("result.txt", "r") as f:
        result = f.read()

    # Send result to HTML
    return render_template('index.html', result=result)

if __name__ == '__main__':
    app.run(debug=True)
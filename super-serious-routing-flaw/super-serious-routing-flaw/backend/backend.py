from flask import Flask, request, jsonify
import os

app = Flask(__name__)

FLAG = os.environ.get('FLAG', 'FLAG{example_flag}')

@app.route('/hehe', defaults={'path': ''}, methods=['GET'])
def hehe(path=""):
    return jsonify({'message': 'hehe', 'status': 'ok'})

@app.route('/hehe/greeting', methods=['GET'])
def hehe_greetings(path=""):
    account = request.args.get('account') 
    if account:
        return jsonify({'message': f'hello {account}', 'status': 'ok'})
    return jsonify({'message': 'hello guest', 'status': 'still ok'})

@app.route('/flag', methods=['GET'])
@app.route('/flag/<path:path>', methods=['GET'])
def flag(path=""):
    # Example guard for a CTF: only return flag when a special header is present
    return jsonify({'message': FLAG, 'status': 'ok', 'author_message': 'Congrats! GG! I hope you find this by yourself =]] (without ChatGPT, Gemini, ...)'})


if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)

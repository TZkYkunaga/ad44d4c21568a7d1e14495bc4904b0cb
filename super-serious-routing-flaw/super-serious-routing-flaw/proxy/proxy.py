from flask import Flask, request, Response, send_from_directory
import requests
import os
import re
from urllib.parse import quote

app = Flask(__name__)

BACKEND_URL = os.environ.get('BACKEND_URL', 'http://backend:5000')


def strip_hop_by_hop_headers(headers):
    # Remove headers that should not be forwarded per RFC
    hop_by_hop = ['connection', 'keep-alive', 'proxy-authenticate', 'proxy-authorization',
                  'te', 'trailers', 'transfer-encoding', 'upgrade']
    return {k: v for k, v in headers.items() if k.lower() not in hop_by_hop}

def get_email_from_url(path: str) -> str:
    m = re.match(r'^/?(?P<email>[^/]+@[^/]+)(?:/|$)', path)
    email = m.group('email').strip() if m else None
    return email

@app.route('/hehe', defaults={'path': ''}, methods=['GET'])
@app.route('/hehe/<path:path>', methods=['GET'])
def proxy_hehe(path: str = ''):
    req_path = request.path

    if '/..' in req_path or '%25' in req_path or '%27' in req_path:
        return ('LMAO Path Travesal Fuzz', 400)
    
    if 'alert' in req_path.lower() or 'script' in req_path.lower():
        return ('LMAO XSS Fuzz', 400)

    if '{{' in req_path or '{%' in req_path:
        return ('LMAO SSTI Fuzz', 400)

    headers = dict(request.headers)
    headers.pop('Host', None)
    headers = strip_hop_by_hop_headers(headers)

    email = get_email_from_url(path)
    
    if email:
        path_after_email_remove  = path[len(email):].lstrip('/')
        forward_path = 'hehe/' + path_after_email_remove + '?account=' + quote(email)
    else:
        forward_path = 'hehe/' + path

    url = f"{BACKEND_URL.rstrip('/')}/{forward_path}"

    try:
        resp = requests.request(
            method=request.method,
            url=url,
            headers=headers,
            data=request.get_data(),
            allow_redirects=False,
            timeout=3,
        )
    except requests.RequestException as e:
        return (f'Bad Gateway: {e}', 502)

    excluded_headers = ['content-encoding', 'content-length', 'transfer-encoding', 'connection']
    response_headers = [(name, value) for name, value in resp.headers.items() if name.lower() not in excluded_headers]

    return Response(resp.content, status=resp.status_code, headers=response_headers)


@app.route('/', methods=['GET'])
def index():
    return send_from_directory('.', 'index.html')

if __name__ == '__main__':
    port = int(os.environ.get('PORT', 80))
    app.run(host='0.0.0.0', port=port)

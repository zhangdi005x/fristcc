#!/usr/bin/env python3
"""
Claude Code Web Server (带密码保护)
"""

import subprocess
import json
import hashlib
import os
from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import parse_qs, urlparse
import base64

# 设置密码
PASSWORD = "claude2024"

class ClaudeHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        """处理 GET 请求"""
        # 检查认证
        if not self.check_auth():
            self.send_auth_request()
            return

        if self.path == '/' or self.path == '/index.html':
            self.send_response(200)
            self.send_header('Content-type', 'text/html; charset=utf-8')
            self.end_headers()
            self.wfile.write(self.get_html().encode('utf-8'))
        elif self.path.startswith('/api/claude'):
            query = parse_qs(urlparse(self.path).query)
            prompt = query.get('prompt', [''])[0]

            if prompt:
                result = self.run_claude(prompt)
                self.send_response(200)
                self.send_header('Content-type', 'application/json; charset=utf-8')
                self.end_headers()
                self.wfile.write(json.dumps({'response': result}).encode('utf-8'))
            else:
                self.send_response(400)
                self.send_header('Content-type', 'application/json')
                self.end_headers()
                self.wfile.write(json.dumps({'error': 'Missing prompt'}).encode('utf-8'))
        else:
            self.send_response(404)
            self.end_headers()

    def check_auth(self):
        """检查 Basic Auth"""
        auth_header = self.headers.get('Authorization')
        if auth_header and auth_header.startswith('Basic '):
            try:
                decoded = base64.b64decode(auth_header[6:]).decode('utf-8')
                username, password = decoded.split(':', 1)
                return password == PASSWORD
            except:
                return False
        return False

    def send_auth_request(self):
        """发送认证请求"""
        self.send_response(401)
        self.send_header('WWW-Authenticate', 'Basic realm="Claude Code"')
        self.send_header('Content-type', 'text/html')
        self.end_headers()
        self.wfile.write(b'<h1>401 - Need Password</h1>')

    def run_claude(self, prompt):
        """调用 Claude CLI"""
        try:
            # 使用完整路径
            claude_path = r"C:\Users\30528\.local\bin\claude.exe"
            cmd = [claude_path, '-p', prompt]
            result = subprocess.run(
                cmd,
                capture_output=True,
                text=True,
                timeout=120,  # 增加到 120 秒
                cwd=os.getcwd()
            )
            return result.stdout if result.returncode == 0 else f"Error: {result.stderr}"
        except subprocess.TimeoutExpired:
            return "Error: 请求超时，请重试"
        except Exception as e:
            return f"Error: {str(e)}"

    def get_html(self):
        """返回 HTML 页面"""
        return '''<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Claude Code</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body { font-family: -apple-system, sans-serif; background: #1a1a2e; color: #eee; min-height: 100vh; padding: 20px; }
        .container { max-width: 800px; margin: 0 auto; }
        h1 { text-align: center; color: #00d4ff; margin-bottom: 20px; }
        textarea { width: 100%; height: 100px; background: #0f3460; color: #eee; border: 1px solid #00d4ff; border-radius: 8px; padding: 15px; font-size: 16px; }
        button { background: #00d4ff; color: #1a1a2e; border: none; padding: 12px; font-size: 16px; font-weight: bold; border-radius: 8px; cursor: pointer; margin-top: 10px; width: 100%; }
        button:hover { background: #00ff88; }
        .response { background: #16213e; padding: 20px; border-radius: 10px; margin-top: 20px; min-height: 150px; white-space: pre-wrap; }
    </style>
</head>
<body>
    <div class="container">
        <h1>Claude Code</h1>
        <textarea id="prompt" placeholder="输入问题..."></textarea>
        <button onclick="ask()">发送</button>
        <div class="response" id="response">等待输入...</div>
    </div>
    <script>
        async function ask() {
            const p = document.getElementById('prompt').value.trim();
            if (!p) return;
            document.getElementById('response').textContent = '思考中...';
            const r = await fetch('/api/claude?prompt=' + encodeURIComponent(p));
            const d = await r.json();
            document.getElementById('response').textContent = d.response || d.error;
        }
    </script>
</body>
</html>'''

def main():
    port = 8080
    server = HTTPServer(('0.0.0.0', port), ClaudeHandler)
    print(f"Claude Code Web Server 启动成功!")
    print(f"本地访问: http://localhost:{port}")
    print(f"手机访问: http://你的IP地址:{port}")
    print(f"密码: {PASSWORD}")
    print(f"按 Ctrl+C 停止")
    server.serve_forever()

if __name__ == '__main__':
    main()

#!/usr/bin/env python3
"""
Claude Code Web API Server
通过浏览器访问 Claude Code
"""

import subprocess
import json
from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import parse_qs, urlparse
import os

class ClaudeHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        """处理 GET 请求"""
        if self.path == '/' or self.path == '/index.html':
            self.send_response(200)
            self.send_header('Content-type', 'text/html; charset=utf-8')
            self.end_headers()
            self.wfile.write(self.get_html().encode('utf-8'))
        elif self.path == '/api/claude':
            # 获取查询参数
            query = parse_qs(urlparse(self.path).query)
            prompt = query.get('prompt', [''])[0]

            if prompt:
                # 调用 Claude CLI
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

    def run_claude(self, prompt):
        """调用 Claude CLI"""
        try:
            # 使用 claude 命令
            cmd = ['claude', '-p', prompt]
            result = subprocess.run(
                cmd,
                capture_output=True,
                text=True,
                timeout=60,
                cwd=os.getcwd()
            )
            return result.stdout if result.returncode == 0 else f"Error: {result.stderr}"
        except subprocess.TimeoutExpired:
            return "Error: Request timed out"
        except Exception as e:
            return f"Error: {str(e)}"

    def get_html(self):
        """返回 HTML 页面"""
        return '''
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Claude Code Web</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
            background: #1a1a2e;
            color: #eee;
            min-height: 100vh;
            padding: 20px;
        }
        .container {
            max-width: 800px;
            margin: 0 auto;
        }
        h1 {
            text-align: center;
            color: #00d4ff;
            margin-bottom: 30px;
            font-size: 2em;
        }
        .input-area {
            background: #16213e;
            padding: 20px;
            border-radius: 10px;
            margin-bottom: 20px;
        }
        textarea {
            width: 100%;
            height: 120px;
            background: #0f3460;
            color: #eee;
            border: 1px solid #00d4ff;
            border-radius: 8px;
            padding: 15px;
            font-size: 16px;
            resize: vertical;
        }
        textarea:focus { outline: none; border-color: #00ff88; }
        button {
            background: #00d4ff;
            color: #1a1a2e;
            border: none;
            padding: 12px 30px;
            font-size: 16px;
            font-weight: bold;
            border-radius: 8px;
            cursor: pointer;
            margin-top: 10px;
            width: 100%;
        }
        button:hover { background: #00ff88; }
        button:disabled { background: #666; cursor: not-allowed; }
        .response-area {
            background: #16213e;
            padding: 20px;
            border-radius: 10px;
            min-height: 200px;
            white-space: pre-wrap;
            word-wrap: break-word;
            line-height: 1.6;
        }
        .loading { color: #00d4ff; }
        .error { color: #ff6b6b; }
        .info {
            text-align: center;
            color: #888;
            margin-top: 20px;
            font-size: 14px;
        }
    </style>
</head>
<body>
    <div class="container">
        <h1>🤖 Claude Code Web</h1>
        <div class="input-area">
            <textarea id="prompt" placeholder="输入你的问题..."></textarea>
            <button id="submit" onclick="askClaude()">发送</button>
        </div>
        <div class="response-area" id="response">
            等待输入...
        </div>
        <div class="info">
            通过手机浏览器访问此页面即可使用 Claude Code
        </div>
    </div>

    <script>
        async function askClaude() {
            const prompt = document.getElementById('prompt').value.trim();
            if (!prompt) return;

            const responseDiv = document.getElementById('response');
            const submitBtn = document.getElementById('submit');

            submitBtn.disabled = true;
            submitBtn.textContent = '思考中...';
            responseDiv.innerHTML = '<span class="loading">⏳ Claude 正在思考...</span>';

            try {
                const response = await fetch(`/api/claude?prompt=${encodeURIComponent(prompt)}`);
                const data = await response.json();

                if (data.error) {
                    responseDiv.innerHTML = `<span class="error">❌ ${data.error}</span>`;
                } else {
                    responseDiv.textContent = data.response;
                }
            } catch (error) {
                responseDiv.innerHTML = `<span class="error">❌ 请求失败: ${error.message}</span>`;
            } finally {
                submitBtn.disabled = false;
                submitBtn.textContent = '发送';
            }
        }

        // 支持 Ctrl+Enter 发送
        document.getElementById('prompt').addEventListener('keydown', function(e) {
            if (e.ctrlKey && e.key === 'Enter') {
                askClaude();
            }
        });
    </script>
</body>
</html>
'''

def main():
    port = 8080
    server = HTTPServer(('0.0.0.0', port), ClaudeHandler)
    print(f"🤖 Claude Code Web Server 已启动!")
    print(f"📱 本地访问: http://localhost:{port}")
    print(f"📱 手机访问: http://你的IP地址:{port}")
    print(f"按 Ctrl+C 停止服务器")

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\n服务器已停止")
        server.server_close()

if __name__ == '__main__':
    main()

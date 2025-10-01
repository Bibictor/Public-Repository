from datetime import datetime
from http.server import HTTPServer, BaseHTTPRequestHandler
import json

class TimeHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path == '/time':
            # Get current time in required format
            current_time = datetime.now().strftime("%d/%m/%Y %H:%M:%S")
            
            # Prepare response
            response = {'timestamp': current_time}
            
            # Send response
            self.send_response(200)
            self.send_header('Content-Type', 'application/json')
            self.end_headers()
            self.wfile.write(json.dumps(response).encode())
        else:
            self.send_response(404)
            self.end_headers()

def run(port=8000):
    server_address = ('', port)
    httpd = HTTPServer(server_address, TimeHandler)
    print(f"Starting time server on port {port}...")
    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        httpd.server_close()
        print("\nTime server stopped")

if __name__ == '__main__':
    run()

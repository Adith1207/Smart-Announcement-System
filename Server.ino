#include <ESP8266WiFi.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>

const char* ssid = "KS";
const char* pswd = "Karthik@2006";

AsyncWebServer server(80); // Start a server on port 80

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Audio Announcement System</title>
    <script src="https://cdn.tailwindcss.com"></script>
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600;700&display=swap" rel="stylesheet">
    <style>
        body { font-family: 'Inter', sans-serif; }
    </style>
</head>
<body class="bg-gray-100 flex items-center justify-center min-h-screen">
    <div class="w-full max-w-lg mx-auto bg-white p-8 rounded-xl shadow-lg">
        <div class="text-center mb-8">
            <h1 class="text-3xl font-bold text-gray-800">Audio Announcement System</h1>
            <p class="text-gray-500 mt-2">Upload a .WAV file to play an announcement.</p>
        </div>

        <form id="uploadForm" method="POST" action="/upload" enctype="multipart/form-data" class="space-y-6">
            <div>
                <label for="audioFile" class="block text-sm font-medium text-gray-700 mb-1">Select WAV File</label>
                <input type="file" id="audioFile" name="audioFile" accept=".wav" class="w-full text-sm text-gray-500 file:mr-4 file:py-2 file:px-4 file:rounded-full file:border-0 file:text-sm file:font-semibold file:bg-blue-50 file:text-blue-700 hover:file:bg-blue-100" required>
            </div>
            <div>
                <button type="submit" class="w-full bg-blue-600 text-white font-bold py-3 px-4 rounded-lg hover:bg-blue-700 focus:outline-none focus:ring-2 focus:ring-offset-2 focus:ring-blue-500">
                    Upload and Play
                </button>
            </div>
        </form>
        <div id="status" class="mt-4 text-center text-gray-600"></div>
    </div>

    <script>
        document.getElementById('uploadForm').addEventListener('submit', function(event) {
            event.preventDefault();
            const formData = new FormData(this);
            const statusDiv = document.getElementById('status');
            statusDiv.textContent = 'Uploading...';

            fetch('/upload', {
                method: 'POST',
                body: formData
            })
            .then(response => response.text())
            .then(data => {
                console.log(data);
                statusDiv.textContent = data;
            })
            .catch(error => {
                console.error('Error:', error);
                statusDiv.textContent = 'Upload failed!';
            });
        });
    </script>
</body>
</html>
)rawliteral";

void setup() {
    // Start serial for debugging AND for communication with STM32
    Serial.begin(921600);

    WiFi.begin(ssid, pswd);
    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        // Using Serial for debugging here, but remember it's also for data transfer
    }

    // Server routing
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send_P(200, "text/html", index_html);
    });

    server.on("/upload", HTTP_POST, 
        // This part is the success response, it's perfect as is.
        [](AsyncWebServerRequest *request){ 
            request->send(200, "text/plain", "Audio sent to STM32 for playback!");
        }, 
        // This is the updated upload handler function.
        [](AsyncWebServerRequest *request, String filename, size_t index, uint8_t *data, size_t len, bool final){
            // A static variable to keep track of how many header bytes we still need to skip.
            // It's static so it remembers its value between calls to this function for the same file.
            static size_t headerBytesToSkip;

            if (index == 0) {
                // This is the first chunk of a new file. Reset the skip counter.
                headerBytesToSkip = 44; 
            }

            // Figure out how many bytes of the current chunk are part of the header.
            size_t skipNow = (headerBytesToSkip < len) ? headerBytesToSkip : len;

            // The actual audio data starts after the bytes we need to skip.
            uint8_t *audioData = data + skipNow;
            // The length of the audio data is the total length minus what we skipped.
            size_t audioDataLen = len - skipNow;
            
            // Update the master skip counter.
            headerBytesToSkip -= skipNow;

            // If there's any actual audio data in this chunk, send it to the STM32.
            if (audioDataLen > 0) {
                Serial.write(audioData, audioDataLen);
            }
        }
    );
    
    server.begin();
}

void loop() {
    // Nothing needed here for AsyncWebServer
}
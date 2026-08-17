#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

const char* SSID = "YOUR_WIFI_NAME";
const char* PASSWORD = "YOUR_WIFI_PASSWORD";

WiFiClient client;

void setup()
{
    Serial.begin(9600); // Receives from Arduino

    WiFi.begin(SSID, PASSWORD);

    Serial.println("CONNECTING TO WIFI...");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWIFI CONNECTED");
    Serial.println(WiFi.localIP());
}

void loop()
{
    if (Serial.available())
    {
        String data = Serial.readStringUntil('\n');
        // Example: 11.123456,77.654321,1,0

        data.trim();

        // Format into JSON
        int firstComma = data.indexOf(',');
        int secondComma = data.indexOf(',', firstComma + 1);
        int thirdComma = data.indexOf(',', secondComma + 1);

        if (firstComma > 0 &&
            secondComma > 0 &&
            thirdComma > 0)
        {
            String lat = data.substring(0, firstComma);
            String lng = data.substring(firstComma + 1, secondComma);
            String s1 = data.substring(secondComma + 1, thirdComma);
            String s2 = data.substring(thirdComma + 1);

            String payload =
                "{\"lat\":" + lat +
                ",\"lng\":" + lng +
                ",\"seats\":[" + s1 + "," + s2 + "]}";

            if (WiFi.status() == WL_CONNECTED)
            {
                HTTPClient http;

                http.begin(client,
                    "http://YOUR_PC_IP:5000/upload");

                http.addHeader("Content-Type",
                               "application/json");

                int httpCode = http.POST(payload);

                http.end();
            }
        }
    }
}
#include "WiFiManager.h"


namespace com
{
namespace elemental
{
namespace biblioteca
{
namespace network
{


WiFiManager::WiFiManager(
        ESPAtDriver& driver
)
:
_esp(driver)
{

}



bool WiFiManager::begin() {
    //_esp.begin(ESP_SERIAL_BAUD);
     sendAT("AT+RFPOWER=50");

    delay(500);

    flushESP();
    Serial.println(
        F("[WiFi] Iniciando ESP-01...")
    );
    String resp = sendAT("AT");
    if(resp.indexOf("OK") == -1)
    {
        Serial.println(
            F("[WiFi] ERROR: ESP no responde")
        );
        return false;
    }

    Serial.println(
        F("[WiFi] ESP detectado")
    );


    sendAT("AT+CWMODE=1");


    delay(500);


    sendAT("AT+SLEEP=0");


    delay(200);


   sendAT("AT+CWQAP",3000);

delay(1000);

flushESP();

return reconnect();

}

bool WiFiManager::sendRaw(
        const String& data
)
{

    return _esp.writeRaw(
        data.c_str()
    );

}

bool WiFiManager::readRaw(
        String& data
)
{

    return _esp.readRaw(data);

}

bool WiFiManager::reconnect()
{

    String cmd;


    cmd = "AT+CWJAP=\"";
    cmd += WIFI_SSID;
    cmd += "\",\"";
    cmd += WIFI_PASSWORD;
    cmd += "\"";



    Serial.println(
        F("[WiFi] Conectando...")
    );



    String resp = sendAT(
        cmd,
        20000,
        "WIFI CONNECTED"
    );



    if(resp.indexOf("WIFI CONNECTED") != -1)
    {

        waitFor(
            "GOT IP",
            5000
        );


        delay(1000);


        Serial.println(
            F("[WiFi] Conectado")
        );


        Serial.println(
            getIP()
        );


        return true;

    }



    if(resp.indexOf("ALREADY CONNECTED") != -1)
    {
        return true;
    }



    return false;

}



bool WiFiManager::isConnected()
{

    String resp = sendAT(
        "AT+CWJAP?",
        5000
    );


    return
        resp.indexOf("+CWJAP:") != -1 &&
        resp.indexOf("No AP") == -1;

}



String WiFiManager::getIP()
{

    String resp = sendAT(
        "AT+CIFSR"
    );


    int pos = resp.indexOf("STAIP,\"");

if(pos < 0)
    return "";

pos += strlen("STAIP,\"");


    int end = resp.indexOf(
        "\"",
        pos
    );


    return resp.substring(
        pos,
        end
    );

}



String WiFiManager::sendAT(
        const String& cmd,
        unsigned int timeoutMs,
        const String& waitForStr
)
{

    flushESP();


    // Si estábamos esperando el prompt ">" de un AT+CIPSEND anterior
    // que nunca se resolvió (p.ej. por timeout), no queremos arrastrar
    // esa señal hacia este comando nuevo.
    _esp.clearPrompt();


    bool waitingForPrompt = (waitForStr == ">");


    _esp.send(cmd.c_str());
     delay(10);



    String response;


    unsigned long start = millis();



    while(
        millis() - start < timeoutMs
    )
    {


        _esp.update();


        // ── Caso especial: prompt ">" ───────────────────────────
        // No pasa por readCommand()/CommandQueue porque el ESP no lo
        // termina con '\n' (ver ESPAtDriver::readLine). Se detecta a
        // nivel de bytes vía promptPending(), evitando el deadlock de
        // esperar una línea completa que nunca va a llegar mientras
        // el ESP está esperando que nosotros le mandemos datos.
        if(waitingForPrompt && _esp.promptPending())
        {

            _esp.clearPrompt();

            response += ">";

            return response;

        }


        Command command;



        while(
            _esp.readCommand(command)
        )
        {

            Serial.print("Tipo = ");
            Serial.println((int)command.type());
            Serial.print("Data = ");
            Serial.println(command.data());
            response += extractCommand(command);



            if(
                waitForStr.length() &&
                response.indexOf(waitForStr) != -1
            )
            {
                return response;
            }


        }



        if(waitForStr.length()==0)
        {

            if(
                response.indexOf("OK")!=-1 ||
                response.indexOf("ERROR")!=-1 ||
                response.indexOf("FAIL")!=-1
            )
            {
                break;
            }

        }


    }



    return response;

}



bool WiFiManager::waitFor(
        const String& target,
        unsigned int timeoutMs
)
{

    String buffer;


    unsigned long start = millis();



    while(
        millis()-start < timeoutMs
    )
    {

        _esp.update();



        Command command;



        while(
            _esp.readCommand(command)
        )
        {

            buffer += extractCommand(command);


            if(buffer.indexOf(target)!=-1)
                return true;

        }

    }



    return false;

}



void WiFiManager::flushESP()
{
    String basura;

    while(_esp.readRaw(basura))
    {
        basura = "";
    }

    Command command;

    while(_esp.readCommand(command))
    {

    }
}



String WiFiManager::extractCommand(const Command& command)
{
    switch(command.type())
    {
        case Command::Type::Ok:
            return "OK\n";

        case Command::Type::Error:
            return "ERROR\n";

        case Command::Type::Fail:
            return "FAIL\n";

        case Command::Type::Connect:
            return "CONNECT\n";

        case Command::Type::Closed:
            return "CLOSED\n";

        case Command::Type::WifiConnected:
            return "WIFI CONNECTED\n";

        case Command::Type::WifiGotIp:
            return "WIFI GOT IP\n";

        case Command::Type::WifiDisconnected:
            return "WIFI DISCONNECT\n";

        case Command::Type::Ready:
            return "ready\n";

        case Command::Type::Busy:
            return "busy p...\n";

        case Command::Type::Prompt:
            return ">\n";

        default:
            return String(command.data()) + "\n";
    }
}

String WiFiManager::toHex(
        uint8_t* buf,
        uint8_t len
)
{

    String result;


    for(uint8_t i=0;i<len;i++)
    {

        if(buf[i]<16)
            result += "0";


        result += String(
            buf[i],
            HEX
        );

    }


    return result;

}



String WiFiManager::hmacSha256(
        const String& key,
        const String& data
)
{

    Sha256.initHmac(
        (uint8_t*)key.c_str(),
        key.length()
    );


    Sha256.print(
        data
    );


    return toHex(
        Sha256.resultHmac(),
        32
    );

}



String WiFiManager::buildHmacData(
        unsigned long ts,
        const String& path,
        const String& body
)
{

    return
        String(ts)+
        path+
        body;

}


void WiFiManager::syncTime(const String &host, int port)
{
  String openCmd = "AT+CIPSTART=\"TCP\",\"" + host + "\"," + String(port);
  String resp = sendAT(openCmd, 10000, "CONNECT");

if (resp.indexOf("FAIL") != -1 ||
    resp.indexOf("ERROR") != -1 ||
    resp.indexOf("CONNECT") == -1)
{
    Serial.println(F("[NTP] ERROR: no se pudo conectar"));
    return;
}

  String request = "GET /time HTTP/1.1\r\n";
  request += "Host: " + host + "\r\n";
  request += "Connection: close\r\n\r\n";

  String sendCmd = "AT+CIPSEND=" + String(request.length());
  String prompt = sendAT(sendCmd, 3000, ">");
  if (prompt.indexOf(">") == -1) {
    sendAT("AT+CIPCLOSE");
    return;
  }

 _esp.writeRaw(request.c_str());

if(!waitFor("SEND OK",3000))
{
    Serial.println(F("[NTP] ERROR SEND"));
    return;
}

  // Solo LEER en este loop, nada de comandos AT acá dentro
  String httpResp = "";
  unsigned long start = millis();


while (millis() - start < 5000)
{
    _esp.update();

    String chunk;

    while (_esp.readRaw(chunk))
    {
        httpResp += chunk;
    }

    if(httpResp.indexOf("CLOSED") != -1)
    {
        break;
    }
}




  if (httpResp.indexOf("CLOSED") == -1) {
    Serial.println(F("[NTP] WARNING: no llegó CLOSED"));
  }

  // Cerrar UNA sola vez, después de terminar de leer
  sendAT("AT+CIPCLOSE", 2000);
  flushESP();

  // Parsear {"t":1750000000}
  int idx = httpResp.indexOf("\"t\":");
  if (idx != -1) {
    unsigned long serverTs = httpResp.substring(idx + 4).toInt();
    _unixOffset = serverTs - (millis() / 1000);
    Serial.print(F("[NTP] Sincronizado. Unix offset: "));
    Serial.println(_unixOffset);
  } else {
    Serial.println(F("[NTP] ERROR: no se pudo parsear timestamp"));
  }
}

unsigned long WiFiManager::unixNow()
{

    return
        _unixOffset +
        millis()/1000;

}



}
}
}
}
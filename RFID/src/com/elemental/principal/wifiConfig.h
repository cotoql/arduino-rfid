
#pragma once
#include "secrets.h"

#define WIFI_ENABLED      // WiFi y llamadas REST activas



  // ── WiFi (solo si WIFI_ENABLED está definido) ─────────────
  #ifdef WIFI_ENABLED
  
    // -- Parametros de conexión servidor Node.js
    #define SERVER_HOST_STR     "192.168.137.1"
    #define SERVER_PORT_NUM     3000
    #define HTTP_TIMEOUT_MS_NUM 8000
 
    // -- Router win11 ---
    #define WIFI_SSID "BEETLEJUICE 1059"
  

 #endif
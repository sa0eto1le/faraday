#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

// Configuration du réseau local
const char* SSID = "Faraday";
const IPAddress AP_IP(192, 168, 4, 1);
const IPAddress SUBNET(255, 255, 255, 0);
const byte DNS_PORT = 53;

// Services réseau
WebServer webServer(80);
DNSServer dnsServer;

void afficherPortail() {
  webServer.send(200, "text/html; charset=utf-8",
    "<h1>FARADAY</h1>"
    "<p>Tu viens de rendormir Faraday...</p>"
    "<p>Il ne demandait pourtant qu'à voler...</p>"
  );
}

void setup() {
  Serial.begin(115200);

  // Point d'accès Wi-Fi
  WiFi.mode(WIFI_AP);

  if (!WiFi.softAPConfig(AP_IP, AP_IP, SUBNET)) {
    Serial.println("Erreur de configuration IP.");
    return;
  }

  if (!WiFi.softAP(SSID)) {
    Serial.println("Erreur de creation du point d'acces.");
    return;
  }

  // Serveur DNS
  dnsServer.start(DNS_PORT, "*", AP_IP);

  // Serveur HTTP
  webServer.on("/", HTTP_GET, afficherPortail);
  webServer.onNotFound(afficherPortail);
  webServer.begin();

  // Informations de demarrage
  Serial.println("Faraday");
  Serial.print("Reseau Wi-Fi : ");
  Serial.println(SSID);
  Serial.print("Page locale : http://");
  Serial.println(WiFi.softAPIP());

  Serial.println("En attente de connexion...");
}

void loop() {

  // Traitement des requêtes DNS et HTTP
  dnsServer.processNextRequest();
  webServer.handleClient();

  // Détection des appareils connectés
  int connexions = WiFi.softAPgetStationNum();

  bool endormi = connexions > 0;

  // Mémorisation de l'état précédent
  static int ancienEtat = -1;

  // Réagir uniquement lors d'un changement d'état
  if (endormi != ancienEtat) {

    if (endormi) {
      Serial.println("Faraday dort.");
    } else {
      Serial.println("Faraday est libre.");
    }

    ancienEtat = endormi;
  }
}

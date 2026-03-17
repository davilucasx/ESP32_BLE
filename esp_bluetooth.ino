#include <BLEDevice.h> //controla o dispositivo BLE
#include <BLEServer.h> //cria o servidor BLE
#include <BLEUtils.h> //utilidades internas 
#include <BLE2902.h>  //usado para notificar

  
class MyCallbacks: public BLECharacteristicCallbacks { //cria uma classe personalizada que herda as coisas da BLEcc
  void onWrite(BLECharacteristic *characteristic) { //executada quando o celular envia algo
  Serial.println("onWrite foi chamado!");
    String valor = characteristic->getValue(); //pega o valor que o celular enviou

    if (valor.length() > 0) { //verifica se o valor nao esta vazio 
      Serial.print("Recebido: ");
      Serial.println(valor); //o valor e convertido para que o arduino entenda

      // Resposta do ESP32
      characteristic->setValue("Recebi sua mensagem!");
      characteristic->notify(); // envia automaticamente pro celular
    }
  }
};

void setup() {
  Serial.begin(115200); //conceta na porta do serial monitor 

  BLEDevice::init("ESP32_BLE_TEST"); //ativa o BLE do esp e define o nome do dispositivo 

  BLEServer *server = BLEDevice::createServer(); //o esp32 vira um servidor BLE

  BLEService *service = server->createService("1234"); //organiza os dados em services

  //Criar uma Characteristic. a characteristic é o dado que pode ser lido ou escrito
  BLECharacteristic *characteristic = service->createCharacteristic(
                        "5678", //uuid criado
                        BLECharacteristic::PROPERTY_READ | //celular pode ler 
                        BLECharacteristic::PROPERTY_WRITE |//celular pode enviar dados
                        BLECharacteristic::PROPERTY_NOTIFY //esp envia dados automaticamente
                      );

  characteristic->setValue("Ola BLE"); //define o valor da characteristic, a mensagem

  // 🔹 Ativa notificações para o notify funcionar
  characteristic->addDescriptor(new BLE2902());

  // 🔹 Ativa callback de escrita
  characteristic->setCallbacks(new MyCallbacks());

  service->start(); //inicia o arquivo

  //faz com que o celular consiga detectar sua presença pelo bluetooth
  BLEAdvertising *advertising = BLEDevice::getAdvertising();
  advertising->start();

  Serial.println("BLE ativo...");
}

void loop() {
}
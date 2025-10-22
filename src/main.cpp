#include "BluetoothSerial.h"

 // ライブラリ

BluetoothSerial SerialBT; // SE通信のOJ宣言

unsigned long myTime;

const int relay1 = 25;      // GPIOピン R1 12
const int relay2 = 22;   // GPIOピン R2  14

const int relay3 = 21;      // GPIOピン R3 27
const int relay4 = 19;   // GPIOピン R4 26
  
int val_ipt;    // 入力π変数n
int sst,st2,st3,sst3,stt4,stt5,rikao;


void setup()
{
  //BT処理
  Serial.begin(750000);  //通信速度
  SerialBT.begin("テスト用PICO1"); //SE通信開始 名称
  //SV処理
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  pinMode(relay3, OUTPUT);
  pinMode(relay4, OUTPUT);

  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, HIGH);
  digitalWrite(relay3, HIGH);
  digitalWrite(relay4, HIGH);
     /* SerialBT.println("");
      SerialBT.println("こちらは自動ノコ制御システムver1.0です");
      SerialBT.println("マイコン名ESP32");
      SerialBT.println("使い方");
      SerialBT.println("下降設定は現在0.5秒");
      SerialBT.println("");
      SerialBT.println("オートパイロットを起動するには以下のように記述して下さい");
      SerialBT.println("atl15s10c");
      SerialBT.println("右から始動片道15秒移動を往復10サイクル");
      SerialBT.println("もしくは");
      SerialBT.println("atr15s10c");
      SerialBT.println("左から始動片道15秒移動を往復10サイクル");
      SerialBT.println("");
      SerialBT.println("頭文字atでオートモードを判断しlrで始動位置sまでに秒数cまでにサイクル数を認識します");
      SerialBT.println("秒数サイクル数は3桁でも認識しますst+秒数で往復移動を1サイクルテストできます");
      SerialBT.println("");
      SerialBT.println("単位は片道の秒数往復して1サイクルです");
      SerialBT.println("速度を変えると距離が変化しますご注意下さい");
      SerialBT.println("入力は半角英数字です　それではどうぞ！"); */
}
void loop() {
     
  //BTデータ取得
  if (SerialBT.available()) {
    String receiveData = SerialBT.readStringUntil(';');
    val_ipt=receiveData.toInt();
    myTime = millis()/1000;
      
  //SV入力処理
    if (val_ipt == 93){
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);
       digitalWrite(relay3, HIGH);
       digitalWrite(relay4, HIGH);
        SerialBT.println("緊急停止");
        SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
    } 
         //SV駆動
      else if (val_ipt == 11){
      SerialBT.println("上昇");
      SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       digitalWrite(relay1, LOW);       
       digitalWrite(relay2, HIGH);
    } else if (val_ipt == 10){
      SerialBT.println("上下停止");
      SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);
    } else if (val_ipt == 12){
      SerialBT.println("下降");
      SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);
    } else if (val_ipt == 21){
      SerialBT.println("右走行");
      SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       digitalWrite(relay3, LOW);
       digitalWrite(relay4, HIGH);
    } else if (val_ipt == 20){
      SerialBT.println("走行停止");
      SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       digitalWrite(relay3, HIGH);
       digitalWrite(relay4, HIGH);
    } else if (val_ipt == 22){
      SerialBT.println("左走行");
      SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       digitalWrite(relay3, HIGH);
       digitalWrite(relay4, LOW);
    }     
        //下降タイマー
      else if (val_ipt == 30){
        SerialBT.println("0.05秒降下");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(50); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH); 
    } else if (val_ipt == 31){
      SerialBT.println("0.1秒降下");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);  
       delay(100); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH); 
    } else if (val_ipt == 32){
      SerialBT.println("0.2秒降下0.2cm");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(200); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH); 
    } else if (val_ipt == 33){
      SerialBT.println("0.3秒降下0.5cm");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(300); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);    
    } else if (val_ipt == 34){
      SerialBT.println("0.4秒降下0.5cm");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(400); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);    
    } else if (val_ipt == 35){
      SerialBT.println("0.5秒降下0.6cm");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(500); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);   
    } else if (val_ipt == 36){
      SerialBT.println("0.6秒降下0.8cm");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(600); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH); 
    } else if (val_ipt == 37){
      SerialBT.println("0.7秒降下0.8cm");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(700); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);    
    } else if (val_ipt == 38){
      SerialBT.println("0.8秒降下0.8cm");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(800); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);  
    } else if (val_ipt == 39){
       SerialBT.println("0.9秒降下");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(900); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);   
    } else if (val_ipt == 40){
       SerialBT.println("1秒降下");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);  
       delay(1000); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);    
    } else if (val_ipt == 41){
       SerialBT.println("1.5秒降下");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(1500); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);   
    } else if (val_ipt == 42){
      SerialBT.println("2秒降下");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(2000); 
       digitalWrite(relay1, HIGH);
       digitalWrite(relay2, HIGH);    
    } else 
    
      if (receiveData.startsWith("atl")){

       int bxx = receiveData.indexOf("l");
       int exx = receiveData.indexOf("s");
       String sst2 = receiveData.substring(bxx+1,exx);

       int biginldx = receiveData.indexOf("s");
       int endidx = receiveData.indexOf("c");
       String rikao2 = receiveData.substring(biginldx+1,endidx);

       int fxx = receiveData.indexOf("c");
       int mxx = receiveData.indexOf("b");
       String sst4 = receiveData.substring(fxx+1,mxx);

       int ffx = receiveData.indexOf("b");
       int mmx = receiveData.indexOf("d");
       String sst5 = receiveData.substring(ffx+1,mmx);
       
       sst3=sst2.toInt();
       stt4=sst4.toInt();
       stt5=sst5.toInt();
       rikao=rikao2.toInt();

       sst=sst3*1000;
       st2=stt4*100;
       st3=stt5*100;
       for(int i =0;i<rikao;i++){

        int i2 =i+1;
        int kkt =sst3*2*(rikao-i2);

        if (SerialBT.available()) {
        break;
      }
       SerialBT.println("");
       SerialBT.println("右走行");  
       digitalWrite(relay3, LOW);
       digitalWrite(relay4, HIGH);
       SerialBT.println(""); 
       SerialBT.println("片道" + String(sst3) + "秒移動中です");
       delay(sst);
       SerialBT.println("修正" + String(stt4) + "秒/10 移動");
       delay(st2);
       digitalWrite(relay3, HIGH);
       digitalWrite(relay4, HIGH);
       delay(200);
       SerialBT.println("0.4cm降下します");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(300);  //降下率 
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, HIGH); 
       delay(200);
       
        if (SerialBT.available()) {
        break;
      }
       SerialBT.println(""); 
       SerialBT.println("折返します");
       SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       SerialBT.println("左走行"); 
       digitalWrite(relay3, HIGH);
       digitalWrite(relay4, LOW);
       SerialBT.println("片道" + String(sst3) + "秒移動中です");
       delay(sst);
       SerialBT.println("修正" + String(stt5) + "秒/10 移動");
       delay(st3);
       digitalWrite(relay3, HIGH);
       digitalWrite(relay4, HIGH);
       delay(200);
       SerialBT.println("0.4cm降下します");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(300);  //降下率 
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, HIGH); 
       delay(200);  
       SerialBT.println(""); 
       SerialBT.println("片道" + String(sst3) + "秒往復の" + String(i2) + "/" + String(rikao) + "回目です");
       SerialBT.println("あと" + String(kkt) + "秒です");
       SerialBT.println("片下げ0.5cmの場合" + String(i2*2) + "/" + String(rikao*2) + "cmです");
       SerialBT.println("速度を変えると距離が変化しますご注意下さい");
       SerialBT.println("コマンド" + String(receiveData) + "実行中…");
       SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
      }
      /* SerialBT.println("5秒上昇します");
      myservo.write(up);   
       delay(5000);
       myservo.write(90);*/
       SerialBT.println(""); 
       SerialBT.println("コマンド" + String(receiveData) + "ループ処理が終了しました");
       SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       
    } else if (receiveData.startsWith("atr")){

       int bxx = receiveData.indexOf("r");
       int exx = receiveData.indexOf("s");
       String sst2 = receiveData.substring(bxx+1,exx);

       int biginldx = receiveData.indexOf("s");
       int endidx = receiveData.indexOf("c");
       String rikao2 = receiveData.substring(biginldx+1,endidx);

       int fxx = receiveData.indexOf("c");
       int mxx = receiveData.indexOf("b");
       String sst4 = receiveData.substring(fxx+1,mxx);

       int ffx = receiveData.indexOf("b");
       int mmx = receiveData.indexOf("d");
       String sst5 = receiveData.substring(ffx+1,mmx);     
       
       sst3=sst2.toInt();
       stt4=sst4.toInt();
       stt5=sst5.toInt();
       rikao=rikao2.toInt();

       sst=sst3*1000;
       st2=stt4*100;
       st3=stt5*100;
       
       for(int i =0;i<rikao;i++){

        int i2 =i+1;
        int kkt =sst3*2*(rikao-i2);

        if (SerialBT.available()) {
        break;
      }
       SerialBT.println(""); 
       SerialBT.println("左走行");  
       digitalWrite(relay3, HIGH);
       digitalWrite(relay4, LOW);
       SerialBT.println("片道" + String(sst3) + "秒移動中です");
       delay(sst);
       SerialBT.println("修正" + String(stt4) + "秒/10 移動");
       delay(st2);
       digitalWrite(relay3, HIGH);
       digitalWrite(relay4, HIGH);
       delay(200);
       SerialBT.println("0.4cm降下します");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(300);  //降下率 
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, HIGH);
       delay(200);

      if (SerialBT.available()) {
        break;
      }
       SerialBT.println(""); 
       SerialBT.println("折返します");
       SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       SerialBT.println("右走行");  
       digitalWrite(relay3, LOW);
       digitalWrite(relay4, HIGH);
       SerialBT.println("片道" + String(sst3) + "秒移動中です");
       delay(sst);
       SerialBT.println("修正" + String(stt5) + "秒/10 移動");
       delay(st3);
       digitalWrite(relay3, HIGH);
       digitalWrite(relay4, HIGH);
       delay(200);
       SerialBT.println("0.4cm降下します");
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, LOW);   
       delay(300);  //降下率 
       digitalWrite(relay1, HIGH);       
       digitalWrite(relay2, HIGH); 
       delay(200);  
       SerialBT.println(""); 
       SerialBT.println("片道" + String(sst3) + "秒往復の" + String(i2) + "/" + String(rikao) + "回目です");
       SerialBT.println("あと" + String(kkt) + "秒です");
       SerialBT.println("片下げ0.5cmの場合" + String(i2*2) + "/" + String(rikao*2) + "cmです");
       SerialBT.println("速度を変えると距離が変化しますご注意下さい");
       SerialBT.println("コマンド" + String(receiveData) + "実行中…");
       SerialBT.println("システム起動から" + String(myTime) + "秒経過中…");
       
      }
      /* SerialBT.println("5秒上昇します"); 
      myservo.write(up);   
       delay(5000);
       myservo.write(90); */
       SerialBT.println(""); 
       SerialBT.println("コマンド" + String(receiveData) + "ループ処理が終了しました");
       SerialBT.println("システム起動から" + String(myTime) + "秒経過中…"); 
       
    } else {SerialBT.println("入力は半角英数字です範囲外または無効です");}
    
  }
}

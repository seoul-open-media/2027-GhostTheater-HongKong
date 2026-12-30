void sendAdaptor(uint8_t _wav){
//  Serial.println("sendHeadphone");
  byte s_lenData = 3;
  byte s_data[s_lenData];

  s_data[0] = 255;
  s_data[1] = EXCHANGE_FINISH; //3
  s_data[2] = _wav; //2

  HWSERIAL.write(s_data, s_lenData);
}

void sendRover(uint8_t _act){

  byte s_lenData = 2;
  byte s_data[s_lenData];

  s_data[0] = 255;
  s_data[1] = _act;

  Serial.write(s_data, s_lenData);
}

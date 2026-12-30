void textParser(int _num_packet){
  if (currPacket < _num_packet) {

    String buffer = myFile.readStringUntil('\n');
//    Serial.println(buffer);
    char charBuf[buffer.length() + 1];
    buffer.toCharArray(charBuf, buffer.length() + 1);
    
    String pch;
    pch = strtok (charBuf, " ");

    for (int fileNum = 0; fileNum < TOTAL_NUM_BYTE; fileNum++) {
      incomingPacket[fileNum] = pch.toInt();
//      Serial.print (pch);
//      Serial.print(fileNum);
//      Serial.print(", ");
//      Serial.println(incomingPacket[fileNum]);
      pch = strtok (NULL, " ");
    }

    currPacket++;
  } else if (currPacket >= _num_packet) {
    if (serialType == BOW) {////////////////////////// Repeat if it's Bow
    //  currPacket = 0;
     // isPlaying = true;
      isWaitSeconds = false;
      serial_flag = true;
      serialType = BOW;
      myFile.close();
      myFile1.close();
    }else  if (serialType == RockIsland) {
       myFile.close();
       myFile1.close();
    }

//    myFile = SD.open(filename[0]);
//    currPacket = 0;
//    Serial.println("end of cycle");
  }
}

void textParser1(int _num_packet){
  if (currPacket1 < _num_packet) {

    String buffer = myFile1.readStringUntil('\n');
//    Serial.println(buffer);
    char charBuf[buffer.length() + 1];
    buffer.toCharArray(charBuf, buffer.length() + 1);
    
    String pch;
    pch = strtok (charBuf, " ");

    for (int fileNum = 0; fileNum < TOTAL_NUM_BYTE; fileNum++) {
      incomingPacket1[fileNum] = pch.toInt();
//      Serial.print (pch);
//      Serial.print(fileNum);
//      Serial.print(", ");
//      Serial.println(incomingPacket[fileNum]);
      pch = strtok (NULL, " ");
    }

    currPacket1++;
  } else if (currPacket1 == _num_packet) {
    myFile1.close();
    if(actionType == RockIsland) isAutoPlay = false;
    if(isAutoPlay) bowCount++;
//    myFile1 = SD.open(filename[1]);
//    currPacket1 = 0;
//    Serial.println("end of cycle");
  }
}

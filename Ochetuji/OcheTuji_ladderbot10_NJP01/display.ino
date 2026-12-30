void displayInit() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);

  display.print("Dancing Ladders v.");
  display.println(VERSION);
  display.println();
  display.print("Software v.");
  display.println(SOFT_VERSION);
  display.println();
  display.display();
}


void displayError01() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.print("BNO055_R Not Detected");
  display.display();
}
void displayError02() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.print("BNO055_L Not Detected");
  display.display();
}

void displayError03() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.print("EBIMU Not Detected");
  display.display();
}


void displayError04() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("SD card Error");
  display.display();
}




void displaySensorData() {

  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);

  display.print("Xbee Command:");
  switch (xbee_command) {
    case 0:
      display.println("Start Journey");
      break;
    case 1:
      display.println("Stop");
      break;
    case 2:
      display.println("Sing Bawiseom");
      break;

    default:
      break;
  }

  display.print("state:");
  switch (ladder_state) {
    case 1:
      display.println("ERRECTED");
      break;
    case 2:
      display.println("COLLAPSED");
      break;
    case 3:
      display.println("INBETWEEN");
      break;
    default:
      break;
  }

  display.print("Angle: ");
  display.println(angle);


  display.print("postion_sense: ");
  display.print(position_sense);
  display.display();
}

//Program Sistem Penyimpanan Data Suhu Menggunakan Binary Search Tree
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

struct Node {
  unsigned long timestamp;
  float temperature;
  Node *left;
  Node *right;
};

Node *root = NULL;
Node* insertNode(Node* r, unsigned long t, float temp);
Node* createNode(unsigned long t, float temp);
void inOrder(Node* r);
int countNodes(Node* r);
float bacaSuhu();

Node* createNode(unsigned long t, float temp) {
  Node *n = new Node();
  n->timestamp = t;
  n->temperature = temp;
  n->left = NULL;
  n->right = NULL;
  return n;
}
Node* insertNode(Node* r, unsigned long t, float temp) {
  if (r == NULL) return createNode(t, temp);

  if (t < r->timestamp)
    r->left = insertNode(r->left, t, temp);
  else if (t > r->timestamp)
    r->right = insertNode(r->right, t, temp);

  return r;
}
void inOrder(Node* r) {
  if (r != NULL) {
    inOrder(r->left);
    Serial.print(r->timestamp);
    Serial.print(" ms | ");
    Serial.print(r->temperature);
    Serial.println(" C");
    inOrder(r->right);
  }
}

int countNodes(Node* r) {
  if (r == NULL) return 0;
  return 1 + countNodes(r->left) + countNodes(r->right);
}

float bacaSuhu() {
  int adc = analogRead(A0);
  float volt = adc * (5.0 / 1023.0);
  return (volt - 0.5) * 100.0;
}

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(7, INPUT_PULLUP); 
  pinMode(8, OUTPUT);

  Serial.println("Mulai:");
}

void loop() {

  if (digitalRead(7) == LOW) {
    digitalWrite(8, HIGH);

    float s = bacaSuhu();
    unsigned long t = millis();

    root = insertNode(root, t, s);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Suhu: ");
    lcd.print(s, 1);
    lcd.print(" C");
    int total = countNodes(root);
    lcd.setCursor(0, 1);
    lcd.print("Data: ");
    lcd.print(total);
    Serial.println("\nData Terurut:");
    inOrder(root);

    delay(500);
    digitalWrite(8, LOW);
  }
}



#define red_led_on digitalWrite(4,HIGH)
#define red_led_off digitalWrite(4,LOW)
#define yellow_led_on digitalWrite(5,HIGH)
#define yellow_led_off digitalWrite(5,LOW)
#define green_led_on digitalWrite(6,HIGH)
#define green_led_off digitalWrite(6,LOW)

void setup()
{
	Serial.begin(9600);	
	pinMode(3,INPUT); 	//start button
	pinMode(4,OUTPUT);	//red led	
	pinMode(5,OUTPUT);	//yellow led
	pinMode(6,OUTPUT);	//green led
	pinMode(7,OUTPUT);	//blue led
	pinMode(8,INPUT);   //goal line ir sensor	
	red_led_off;
	yellow_led_off;
	green_led_off;
}

// Tilamuuttujat
int state = 1; // 1 = odotus, 2 = värinsekvenssi, 3 = juoksu käynnissä, 4 = aika lukittu
unsigned long startTime = 0; // Ajastimen aloitusaika
unsigned long elapsedTime = 0; // Kulunut aika millisekunteina
unsigned long sequenceStartTime = 0; // Sekvenssin aloitusaika
unsigned long lastPrintTime = 0; // Viimeksi tulostetun ajan tallennus
bool raceAborted = false; // Juoksun peruutuslipu

void loop()
{
	// Tarkistetaan start-painikkeen paina
	if(digitalRead(3) == HIGH) {
		// Poistetaan värinsekvenssi (sininen vilkutus pois) kun painiketta painetaan
		digitalWrite(7, LOW);

		// Tarkistetaan nykyinen tila
		if(state == 1) {
			// Siirrytään värijenSekvenssi tilaan
			state = 2;
			sequenceStartTime = millis();
			raceAborted = false;
		}
		else if(state == 4) {
			// Palautetaan odotustilaan aika lukitusta tilasta
			state = 1;
			raceAborted = false;
		}

		// Odotetaan painikkeen irrottamista
		delay(50);
		while(digitalRead(3) == HIGH) {
			delay(10);
		}
		delay(50);
	}

	// TILA 1: Odotus - sininen led vilkuttaa
	if(state == 1) {
		// Vilkutetaan sinistä leadia 200ms välein
		unsigned long blinkCycle = (millis() / 200) % 2;
		if(blinkCycle == 0) {
			digitalWrite(7, HIGH); // Sininen päälle
		}
		else {
			digitalWrite(7, LOW); // Sininen pois
		}

		// Nollataan kaikki värit
		red_led_off;
		yellow_led_off;
		green_led_off;
	}

	// TILA 2: Värinsekvenssi (punainen -> keltainen -> vihreä)
	if(state == 2) {
		// Lasketaan kulunut aika sekvenssin alusta
		unsigned long seqElapsed = millis() - sequenceStartTime;

		// Punainen valo 1 sekunnin ajan (0-1000ms)
		if(seqElapsed < 1000) {
			red_led_on;
			yellow_led_off;
			green_led_off;
		}
		// Keltainen valo 1 sekunnin ajan (1000-2000ms)
		else if(seqElapsed < 2000) {
			red_led_off;
			yellow_led_on;
			green_led_off;
		}
		// Vihreä valo syttyy ja juoksu alkaa (yli 2000ms)
		else {
			red_led_off;
			yellow_led_off;
			green_led_on;

			// Siirtyään juoksutilaan kun vihreä syttyy
			state = 3;
			startTime = millis(); // Aloitetaan ajastin
			lastPrintTime = millis();
		}
	}

	// TILA 3: Juoksu käynnissä - ajastin käy, seurataan finish-sensoria
	if(state == 3) {
		// Pidetään vihreä valo päällä
		green_led_on;

		// Tulostetaan aika 100ms välein
		unsigned long currentTime = millis();
		if(currentTime - lastPrintTime >= 100) {
			// Lasketaan kulunut aika sekunneissa (2 desimaalia)
			elapsedTime = currentTime - startTime;
			float seconds = elapsedTime / 1000.0;

			// Tulostetaan aika terminaaliin muodossa XX.XX s
			Serial.print("Aika: ");
			Serial.print(seconds, 2);
			Serial.println(" s");

			lastPrintTime = currentTime;
		}

		// Tarkistetaan IR-sensoria finish-linjalla (pinnilla 8)
		if(digitalRead(8) == HIGH) {
			// Juoksija ylitti finish-linjan
			green_led_off;
			state = 4; // Siirtyään aika lukittu tilaan

			// Tulostetaan lopullinen aika
			float finalTime = elapsedTime / 1000.0;
			Serial.print("LOPULLINEN AIKA: ");
			Serial.print(finalTime, 2);
			Serial.println(" s");
			Serial.println("---");
		}

		// Tarkistetaan 30 sekunnin timeout (jos juoksija ei aloita)
		if(millis() - startTime > 30000 && !raceAborted) {
			// Juoksu peruutetaan timeout jälkeen
			raceAborted = true;
			green_led_off;
			state = 1;
			Serial.println("JUOKSU PERUUTETTU: Timeout 30 sekuntia");
			Serial.println("---");
		}
	}

	// TILA 4: Aika lukittu - näytetään tulos kunnes painiketta painetaan uudelleen
	if(state == 4) {
		// Pidetään värit pois päältä
		red_led_off;
		yellow_led_off;
		green_led_off;
		digitalWrite(7, LOW);

		// Aika pysyy näytöllä odottaen uutta painallusta
	}

	// Pieni viive silmukan uusintaa varten
	delay(10);
}

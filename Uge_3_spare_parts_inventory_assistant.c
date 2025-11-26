// Reservedele-lagerassistent
// Et program der tjekker, om brugerens indtastede delnavn
// matcher med nogen af delene i lageret.

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Hjælpe-makro til at tælle antal elementer i et array
#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

// Listen af reservedele i lageret
const char *inventoryList[] = {
    "Modstand",    "Kondensator", "Spole",
    "Diode",       "Transistor",  "Transformer",
    "Kontakt",     "LED",         "Forstærker",
    "PLC modul",   "Servomotor",  "Kabel"
};

// Antallet af hver reservedel i lageret
const int inventoryAmount[] = {10, 8, 7, 4, 6, 1, 9, 11, 2, 1, 3, 20};

// Antallet af elementer i listen
const size_t listLength = ARRAY_LEN(inventoryList);

// En generel, ikke-versalfølsom strengsammenligningsfunktion
int strcicmp(const char *Str1, const char *Str2) {
  while (*Str1 && *Str2) {
    char c1 = (char)tolower((unsigned char)*Str1);
    char c2 = (char)tolower((unsigned char)*Str2);
    if (c1 != c2) {
      return (int)(unsigned char)c1 - (int)(unsigned char)c2;
    }
    Str1++;
    Str2++;
  }
  return (int)tolower((unsigned char)*Str1) - (int)tolower((unsigned char)*Str2);
}

// Returnerer true hvis inputString matcher nogen streng i arr (ikke-versalfølsom)
bool isStringInArray(const char *arr[], size_t length,
                     const char inputString[], int *stringNumber) {
  for (size_t i = 0; i < length; i++) {
    if (strcicmp(inputString, arr[i]) == 0) {
      *stringNumber = (int)i;
      return true;
    }
  }
  return false;
}

// Finder længden af den længste streng i arrayet
int longestStringInArray(const char *arr[], size_t length) {
  size_t longest = 0;
  for (size_t i = 0; i < length; i++) {
    size_t len = strlen(arr[i]);
    if (len > longest) longest = len;
  }
  return (int)longest;
}

char userInput[50];

int main(void) {
  printf("Hej! Velkommen til lagerassistenten for reservedele.\n");

  // Finder længden af det længste navn for pæn udskrift
  int longestPartName = longestStringInArray(inventoryList, listLength);

  int partNumber = 0;

  while (1) {
    printf("\nHvilken del har du brug for? (skriv 'Hjælp' for hjælp, eller 'Afslut' for at lukke programmet)\n");

    if (!fgets(userInput, sizeof(userInput), stdin)) {
      // EOF eller læsefejl -> afslut pænt
      break;
    }

    // Fjerner linjeskift
    size_t inputLength = strlen(userInput);
    if (inputLength > 0 && userInput[inputLength - 1] == '\n') {
      userInput[inputLength - 1] = '\0';
    }

    if (isStringInArray(inventoryList, listLength, userInput, &partNumber)) {
      printf("Jeg har '%s' på lager til dig.\n", inventoryList[partNumber]);
    } else if (strcicmp(userInput, "Afslut") == 0) {
      break;
    } else if (strcicmp(userInput, "Vis alle dele") == 0) {
      for (size_t i = 0; i < listLength; i++) {
        printf("\n%-*s: %d", longestPartName + 1, inventoryList[i], inventoryAmount[i]);
      }
      printf("\n");
    } else if (strcicmp(userInput, "Hjælp") == 0) {
      printf("Hjælp: Viser en liste over kommandoer.\n"
             "Vis alle dele: Viser alle delenavne og hvor mange der er på lager.\n"
             "Afslut: Lukker programmet.\n");
    } else {
      printf("Jeg har ingen del med navnet '%s'.\n", userInput);
      printf("Når du søger efter dele, så husk at stave korrekt.\n");
    }
  }

  printf("\nFarvel!\n");
  return 0;
}
/*
Digt — Lagerassistentens sang
En liste med dele, på hylderne stå,
fra Modstand til Kabel, i række og på tå.
En stemme spørger blidt: "Hvilken del skal du have?"
Du skriver navnet, jeg søger — jeg svarer dig brave.

Jeg gør bogstaver små, jeg ser kun på indhold,
ingen store forskelle, for match er min sond.
Hvis navnet findes i listen, så siger jeg: "Jeg har den!"
Ellers viser jeg hjælp eller viser hele scenen.

Skriv "Vis alle dele", så ruller min liste frem,
med pæne kolonner og tal — så ser du hvor mange der hænger en rem.
Skriv "Hjælp" for kommandoer — eller "Afslut" når du går,
jeg takker og siger farvel, og lukker min terminaldør på trå'.

Et enkelt værktøj, robust nok til en dag,
det tjekker, sammenligner, svarer stort og småt — uden jag.
Men pas på længden af input, og husk at stave rigtigt,
så hjælper lagerassistenten — trofast, venligt og frit.*/

/*
Kort mapping: hvilke strofer svarer til hvilke kodeafsnit
"En liste med dele..."

beskriver inventoryList[] og inventoryAmount[] i toppen af filen.
"En stemme spørger blidt..."

beskriver programstarten i main og prompten: printf("Hej!...") og while-loopet der spørger: "Hvilken del har du brug for?".
"Jeg gør bogstaver små..."

henviser til strcicmp (case-insensitiv sammenligning) og brugen af isStringInArray.
"Hvis navnet findes..."

beskriver blokken hvor isStringInArray(...) returnerer true og programmet udskriver at delen findes (printf med inventoryList[partNumber]).
"Skriv 'Vis alle dele'..."

beskriver den gren hvor strcicmp(userInput, "Vis alle dele") == 0, og for-loopet der printer alle dele med inventoryAmount[i], formateret med longestPartName.
"Skriv 'Hjælp'..."

beskriver den gren der udskriver hjælpe-teksten.
"Skriv 'Afslut'..."

beskriver den gren der sammenligner med "Afslut" og bryder ud af while-loopet.
"Et enkelt værktøj..."

overordnet beskrivelse af programmets ansvar: input -> søg -> svar.*/

/*
Vigtige kanttilfælde og bemærkninger (edge cases)
Inputlængde:

userInput[50] begrænser input til 49 tegn + nul. Længere indtastninger trunkeres af fgets — det er sikkert, men overvej at øge bufferen hvis lange navne kan forekomme.
Trimning:

Koden fjerner kun et enkelt afsluttende '\n'. Hvis input indeholder '\r' (fx ved nogle miljøer), eller førende/efterfølgende mellemrum, matcher det muligvis ikke som forventet. Overvej at trimme whitespace både for og bag.
Mismatch arrays (sikkerhed):

inventoryList og inventoryAmount har samme antal elementer nu, men der er ingen compile-time check i koden. Hvis de kommer ud af sync, får du ubestemt opførsel ved udskrivning. En _Static_assert ville fange mismatch ved compile-tid.
Vis antal ved direkte match:

Når en bruger indtaster et navn der findes, udskrives kun "Jeg har 'X' på lager til dig." — men ikke hvor mange der er tilbage. Det ville være naturligt også at vise inventoryAmount[partNumber].
Case-insensitiv sammenligning:

strcicmp gør jobbet fint; men POSIX tilbyder strcasecmp/strncasecmp, som kan være enklere. Den hjemmelavede funktion er dog portabel og korrekt brugt (med casting til unsigned char før tolower).
Kommando-kollision:

Hvis en del faktisk hedder præcis "Afslut" eller "Hjælp", så vil programmet tage det som en kommando i stedet for delen. Sandsynligvis urealistisk, men muligt. Løsning: tjek kommandoer før opslag i inventar, eller have en særskilt syntaks for kommandoer (fx begynd med '/hjælp').
Print-format:

Ved "Vis alle dele" bruges printf("\n%-*s: %d", ...) inden for loopet, hvilket efterlader et ekstra newline før hver linje — det fungerer, men kan se lidt ujævnt ud. Du kan i stedet printe uden leading \n og kun tilføje én ny linje mellem overskrifter og listen.
Global state:

userInput er global; det er enkelt men unødvendigt. Flytning til en lokal variabel i main ville være bedre isolering.
*/
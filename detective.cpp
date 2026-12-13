#include <iostream>
#include <string>
using namespace std;

int timeLeft = 30;
int score = 0;

struct Suspect
{
    string name;
    int trust;
};

struct EvidenceItem
{
    string name;
    bool collected;
};

Suspect suspects[4] = {
    {"Elena", 50}, {"Victor", 50}, {"James", 50}, {"Daniel", 50}
};

EvidenceItem evidenceItems[6] = {
    {"Anonymous threatening letter", false},
    {"Photograph of Richard and Noah", false},
    {"Financial business ledger", false},
    {"Richard's broken pocket watch", false},
    {"Small brass key", false},
    {"Richard's secret diary", false}
};

int evidenceCount = 0;

// Evidence collected
bool letterFound = false;
bool photoFound = false;
bool ledgerFound = false;
bool watchFound = false;
bool keyFound = false;
bool diaryFound = false;

// Important discoveries
bool victorConfronted = false;
bool jamesSecret = false;
bool noahDiscovered = false;
bool gameOver = false;

int getChoice(int minimum, int maximum);

void intro();
void mainMenu();

void investigateRoom();
void investigateHall();
void investigateLibrary();
void investigateStudy();
void investigateGarden();

void questionSuspect();
void questionElena();
void questionVictor();
void questionJames();
void questionDaniel();

void showEvidence();
void showStatus();
void finalAccusation();
void showEnding();

void addEvidence(bool& evidence, string name);
void useTime(int amount);


int main()
{
    intro();

    while (!gameOver)
    {
        if (timeLeft <= 0)
        {
            cout << "\nYou have run out of investigation time!\n";
            gameOver = true;
            break;
        }

        mainMenu();
    }

    return 0;
}


int getChoice(int minimum, int maximum)
{
    int choice;

    while (true)
    {
        cout << "\nEnter your choice: ";

        if (cin >> choice &&
            choice >= minimum &&
            choice <= maximum)
        {
            return choice;
        }

        cout << "Invalid choice. Try again.\n";

        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// =====================================
//             INTRODUCTION
// =====================================

void intro()
{
    cout << "\n========================================\n";
    cout << "             THE 11TH HOUR\n";
    cout << "========================================\n";

    cout << "\nDecember 10. 11:00 PM.\n";

    cout << "\nYou are Detective Alex Morgan.\n";

    cout << "\nThree years ago, your brother Noah";
    cout << "\ndisappeared without a trace.\n";

    cout << "\nTonight, you receive an anonymous call.\n";

    cout << "\nUNKNOWN VOICE:";
    cout << "\n\"If you want to know what happened";
    cout << "\nto your brother, come to Blackwood Mansion.\"\n";

    cout << "\nWhen you arrive, you discover that";
    cout << "\nRichard Blackwood has been found dead.\n";

    cout << "\nFour people were inside the mansion.";
    cout << "\nOne of them knows the truth.\n";

    cout << "\nYour investigation begins now...\n";

    cout << "\nYou have 30 investigation minutes.\n";

    cout << "\nPress 1 to enter the mansion.\n";

    getChoice(1, 1);
}

// =====================================
//             MAIN MENU
// =====================================

void mainMenu()
{
    cout << "\n\n========================================\n";
    cout << "             INVESTIGATION\n";
    cout << "========================================\n";

    cout << "\nTime remaining: " << timeLeft << " minutes";
    cout << "\nEvidence collected: " << evidenceCount << "/6";

    cout << "\n\n1. Investigate the mansion";
    cout << "\n2. Question a suspect";
    cout << "\n3. View collected evidence";
    cout << "\n4. View detective status";
    cout << "\n5. Make final accusation";

    int choice = getChoice(1, 5);

    switch (choice)
    {
    case 1:
        investigateRoom();
        break;

    case 2:
        questionSuspect();
        break;

    case 3:
        showEvidence();
        break;

    case 4:
        showStatus();
        break;

    case 5:
        finalAccusation();
        break;
    }
}


void useTime(int amount)
{
    timeLeft -= amount;

    if (timeLeft < 0)
    {
        timeLeft = 0;
    }

    cout << "\n[Time remaining: "
        << timeLeft << " minutes]\n";
}


void addEvidence(bool& evidence, string name)
{
    if (!evidence)
    {
        evidence = true;

        EvidenceItem* itemPtr = evidenceItems;

        for (int i = 0; i < 6; i++)
        {
            if (itemPtr[i].name == name)
            {
                itemPtr[i].collected = true;
                break;
            }
        }

        evidenceCount++;
        score += 10;

        cout << "\n*** NEW EVIDENCE DISCOVERED ***\n";
        cout << name << "\n";
        cout << "Detective score +10\n";
    }
    else
    {
        cout << "\nYou have already collected this evidence.\n";
    }
}

// =====================================
//        INVESTIGATE THE MANSION
// =====================================

void investigateRoom()
{
    cout << "\n========== MANSION ROOMS ==========\n";

    cout << "\n1. Entrance Hall";
    cout << "\n2. Library";
    cout << "\n3. Private Study";
    cout << "\n4. Garden";
    cout << "\n5. Return";

    int choice = getChoice(1, 5);

    switch (choice)
    {
    case 1:
        investigateHall();
        break;

    case 2:
        investigateLibrary();
        break;

    case 3:
        investigateStudy();
        break;

    case 4:
        investigateGarden();
        break;

    case 5:
        return;
    }
}

// =====================================
//             ENTRANCE HALL
// =====================================

void investigateHall()
{
    cout << "\nYou enter the entrance hall.\n";

    cout << "\nThe mansion is unusually quiet.";
    cout << "\nYou notice a folded letter near the stairs.\n";

    addEvidence(letterFound, "Anonymous threatening letter");

    cout << "\nThe letter reads:";
    cout << "\n\"Tonight, the truth will come out.";
    cout << "\nYou cannot hide forever.\"\n";

    useTime(3);
}

// =====================================
//                LIBRARY
// =====================================

void investigateLibrary()
{
    cout << "\nYou enter the library.\n";

    cout << "\nThere are hundreds of books.";
    cout << "\nYou notice a desk with a locked drawer.\n";

    if (!ledgerFound)
    {
        addEvidence(ledgerFound, "Financial business ledger");

        cout << "\nThe ledger contains suspicious";
        cout << "\nfinancial transactions involving Victor.\n";
    }

    if (!keyFound)
    {
        cout << "\nBehind a bookshelf, you discover a small key.\n";

        addEvidence(keyFound, "Small brass key");
    }

    if (keyFound && !diaryFound)
    {
        cout << "\nYou use the key to open the locked drawer.";

        addEvidence(diaryFound, "Richard's secret diary");

        cout << "\nThe diary contains a message:";
        cout << "\n\"Noah contacted me.";
        cout << "\nHe knows what Victor has done.\"\n";

        noahDiscovered = true;
    }

    else if (diaryFound)
    {
        cout << "\nThe drawer is already open.";
    }

    useTime(3);
}

// =====================================
//              PRIVATE STUDY
// =====================================

void investigateStudy()
{
    cout << "\nYou enter Richard's private study.\n";

    cout << "\nThe room contains old photographs";
    cout << "\nand several documents.\n";

    if (!photoFound)
    {
        addEvidence(photoFound, "Photograph of Richard and Noah");

        cout << "\nYou find a photograph of Richard";
        cout << "\nstanding beside your missing brother.\n";
    }

    else
    {
        cout << "\nYou have already collected the photograph.\n";
    }

    if (photoFound && !noahDiscovered)
    {
        cout << "\nOn the back of the photograph:";
        cout << "\n\"Noah - December 7.\"\n";
    }

    useTime(3);
}

// =====================================
//                GARDEN
// =====================================

void investigateGarden()
{
    cout << "\nYou walk into the garden.\n";

    cout << "\nYou notice something near an old bench.\n";

    if (!watchFound)
    {
        addEvidence(watchFound, "Richard's broken pocket watch");

        cout << "\nThe watch stopped at 10:45 PM.\n";
        cout << "Its time may contradict someone's story.\n";
    }
    else
    {
        cout << "\nYou have already examined the watch.\n";
    }

    useTime(3);
}

// =====================================
//           QUESTION SUSPECTS
// =====================================

void questionSuspect()
{
    cout << "\n========== SUSPECTS ==========\n";

    cout << "\n1. Elena Blackwood";
    cout << "\n2. Victor Hale";
    cout << "\n3. James Miller";
    cout << "\n4. Daniel Reed";
    cout << "\n5. Return";

    int choice = getChoice(1, 5);

    switch (choice)
    {
    case 1:
        questionElena();
        break;

    case 2:
        questionVictor();
        break;

    case 3:
        questionJames();
        break;

    case 4:
        questionDaniel();
        break;

    case 5:
        return;
    }
}

// =====================================
//               ELENA
// =====================================

void questionElena()
{
    int choice;

    cout << "\n========== ELENA ==========\n";

    cout << "\nELENA: \"I have nothing to hide.\"";

    cout << "\n\n1. Where were you at 11 PM?";
    cout << "\n2. Did you argue with your father?";
    cout << "\n3. Do you recognize this photograph?";
    cout << "\n4. Leave";

    choice = getChoice(1, 4);

    if (choice == 1)
    {
        cout << "\nELENA: \"I was in my bedroom.\"";
        suspects[0].trust -= 5;
    }

    else if (choice == 2)
    {
        cout << "\nELENA: \"Yes. We argued about his business.";
        cout << "\nBut I never wanted anything bad to happen.\"";

        suspects[0].trust += 5;
    }

    else if (choice == 3)
    {
        if (photoFound)
        {
            cout << "\nELENA: \"That's Noah.";
            cout << "\nMy father was meeting him secretly.\"";

            score += 5;
            suspects[0].trust += 10;
        }
        else
        {
            cout << "\nELENA: \"What photograph?\"";
            cout << "\nYou need to find the photograph first.";
        }
    }

    else
    {
        return;
    }

    useTime(2);
}

// =====================================
//               VICTOR
// =====================================

void questionVictor()
{
    int choice;

    cout << "\n========== VICTOR ==========\n";

    cout << "\nVICTOR: \"Make this quick, detective.\"";

    cout << "\n\n1. Where were you at 11 PM?";
    cout << "\n2. Did you argue with Richard?";
    cout << "\n3. Do you know anything about Noah?";
    cout << "\n4. Show him the financial ledger";
    cout << "\n5. Leave";

    choice = getChoice(1, 5);

    if (choice == 1)
    {
        cout << "\nVICTOR: \"I was in the library.";
        cout << "\nI was reviewing some documents.\"";

        suspects[1].trust -= 5;
    }

    else if (choice == 2)
    {
        cout << "\nVICTOR: \"We disagreed about business.";
        cout << "\nThat doesn't make me a murderer.\"";

        suspects[1].trust -= 5;
    }

    else if (choice == 3)
    {
        if (noahDiscovered)
        {
            cout << "\nVICTOR: \"I told you, I don't know Noah.\"";
            cout << "\nHe seems visibly uncomfortable.";

            suspects[1].trust -= 10;
            victorConfronted = true;
        }
        else
        {
            cout << "\nVICTOR: \"No. I have never heard that name.\"";
        }
    }

    else if (choice == 4)
    {
        if (ledgerFound)
        {
            cout << "\nYou place the ledger on the table.";

            cout << "\n\nVICTOR: \"Where did you get that?\"";

            cout << "\n\nDETECTIVE: \"You tell me.\"";

            cout << "\n\nVICTOR: \"Richard was going to expose";
            cout << "\nmy financial dealings. That's all.\"";

            suspects[1].trust -= 20;
            victorConfronted = true;
            score += 10;
        }
        else
        {
            cout << "\nYou don't have the ledger yet.";
        }
    }

    else
    {
        return;
    }

    useTime(2);
}

// =====================================
//                JAMES
// =====================================

void questionJames()
{
    int choice;

    cout << "\n========== JAMES ==========\n";

    cout << "\nJAMES: \"I have served this family for years.\"";

    cout << "\n\n1. Where were you tonight?";
    cout << "\n2. Did you hear an argument?";
    cout << "\n3. Did you know Noah?";
    cout << "\n4. Leave";

    choice = getChoice(1, 4);

    if (choice == 1)
    {
        cout << "\nJAMES: \"I was preparing dinner.\"";
    }

    else if (choice == 2)
    {
        cout << "\nJAMES: \"I heard voices coming from";
        cout << "\nthe library, but I couldn't identify them.\"";

        suspects[2].trust += 5;
    }

    else if (choice == 3)
    {
        cout << "\nJAMES: \"I knew Noah very well.\"";

        cout << "\n\nDETECTIVE: \"Then why didn't you mention him?\"";

        cout << "\n\nJAMES: \"Because I promised Richard";
        cout << "\nI would protect his secret.\"";

        jamesSecret = true;
        suspects[2].trust += 10;

        score += 5;
    }

    else
    {
        return;
    }

    useTime(2);
}

// =====================================
//                DANIEL
// =====================================

void questionDaniel()
{
    int choice;

    cout << "\n========== DANIEL ==========\n";

    cout << "\nDANIEL: \"I was just doing my job.\"";

    cout << "\n\n1. Why were you outside?";
    cout << "\n2. Did you see anyone near the library?";
    cout << "\n3. Did you know Richard personally?";
    cout << "\n4. Leave";

    choice = getChoice(1, 4);

    if (choice == 1)
    {
        cout << "\nDANIEL: \"I needed some fresh air.\"";
    }

    else if (choice == 2)
    {
        cout << "\nDANIEL: \"I saw Victor near the library.";
        cout << "\nHe looked nervous.\"";

        victorConfronted = true;
        score += 5;
    }

    else if (choice == 3)
    {
        cout << "\nDANIEL: \"Richard was a difficult man.";
        cout << "\nBut I had no reason to hurt him.\"";
    }

    else
    {
        return;
    }

    useTime(2);
}

// =====================================
//            VIEW EVIDENCE
// =====================================

void showEvidence()
{
    cout << "\n========== EVIDENCE FILE ==========\n";

    EvidenceItem* itemPtr = evidenceItems;

    for (int i = 0; i < 6; i++)
    {
        if (itemPtr[i].collected)
            cout << "\n[FOUND] " << itemPtr[i].name;
    }

    if (evidenceCount == 0)
        cout << "\nNo evidence collected yet.";

    cout << "\n\nTotal evidence: "
        << evidenceCount << "/6";

    cout << "\n\nPress 1 to return.";

    getChoice(1, 1);
}

// =====================================
//           DETECTIVE STATUS
// =====================================

void showStatus()
{
    cout << "\n========== DETECTIVE STATUS ==========\n";

    cout << "\nScore: " << score;
    cout << "\nTime remaining: " << timeLeft;

    Suspect* suspectPtr = suspects;

    cout << "\n";

    for (int i = 0; i < 4; i++)
    {
        cout << "\n" << suspectPtr[i].name
            << " TRUST: " << suspectPtr[i].trust;
    }

    cout << "\n\nNoah's connection discovered: ";

    if (noahDiscovered)
        cout << "YES";
    else
        cout << "NO";

    cout << "\n\nPress 1 to return.";

    getChoice(1, 1);
}


void finalAccusation()
{
    int choice;

    cout << "\n========================================\n";
    cout << "             FINAL ACCUSATION\n";
    cout << "========================================\n";

    cout << "\nYou gather all four suspects.";

    cout << "\n\nDETECTIVE:";
    cout << "\n\"I know who is responsible for Richard's death.\"";

    cout << "\n\nWho do you accuse?";

    cout << "\n\n1. Elena";
    cout << "\n2. Victor";
    cout << "\n3. James";
    cout << "\n4. Daniel";

    choice = getChoice(1, 4);

    gameOver = true;

    if (choice == 2)
    {
        cout << "\n\nVICTOR: \"You can't prove anything!\"";

        cout << "\n\nDETECTIVE:";
        cout << "\n\"The ledger reveals your financial dealings.";
        cout << "\nYour story contradicts what Daniel witnessed.";
        cout << "\nAnd Richard's diary connects you to Noah.\"";

        showEnding();
    }

    else
    {
        cout << "\n\nThe suspect looks shocked.";

        cout << "\n\nDETECTIVE:";
        cout << "\n\"I may have made a mistake...\"";

        cout << "\n\nYou accused the wrong person.";

        cout << "\nThe real truth remains undiscovered.";

        cout << "\n\n========== WRONG ACCUSATION ==========";
        cout << "\nGAME OVER.";
        cout << "\nFinal score: " << score;
    }
}

void showEnding()
{
    cout << "\n\n========================================\n";
    cout << "              CASE SOLVED\n";
    cout << "========================================\n";

    if (photoFound && diaryFound && jamesSecret
        && ledgerFound && watchFound && letterFound)
    {
        cout << "\nENDING: THE PERFECT DETECTIVE";

        cout << "\n\nYou uncovered every major clue.";
        cout << "\nYou identified Victor and discovered";
        cout << "\nthe truth about Noah.";

        cout << "\n\nJames finally reveals that Noah";
        cout << "\nhad contacted him recently.";

        cout << "\nThe case is completely solved.";
    }

    else if (photoFound && diaryFound)
    {
        cout << "\nENDING: THE HIDDEN TRUTH";

        cout << "\n\nYou identified Victor.";
        cout << "\nYou also discovered that Noah";
        cout << "\nwas alive after his disappearance.";

        cout << "\nBut some questions remain unanswered.";
    }

    else
    {
        cout << "\nENDING: JUSTICE SERVED";

        cout << "\n\nVictor is exposed for his role";
        cout << "\nin Richard's death.";

        cout << "\nHowever, the mystery of Noah";
        cout << "\nremains unresolved.";
    }

    cout << "\n\nFinal evidence: " << evidenceCount << "/6";
    cout << "\nFinal score: " << score;

    cout << "\n\nTHANK YOU FOR PLAYING!";
    cout << "\n========================================\n";
}

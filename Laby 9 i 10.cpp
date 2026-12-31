#include <iostream>
#include <stdio.h>
using namespace std;

void insertNode(int key, string data);
void displayList();
void DeleteElement();
void ModifyElement();
void ListStatistics();

struct Node {
    int key = -1;
    string data = "";
    Node* next = nullptr; // utowrzenie wskaźnika next (na następny element), który początkowo nie wskazuje na żaden obiekt
};

Node* findNode(int key); // funkcja zwraca wskaźnik na obiekt struktury Node (na cały węzeł)
void SearchElement();

Node* head = nullptr; // utworzenie wskaźnika head, który wskazuje na pierwszy element list, początkowo jest pusty
Node* lastAdded = nullptr; // utworzenie wskaźnika lastAdded, który wskazuje na ostatnio dodany element listy, początkowo pusty

void insertNode(int key, string data) {

    Node* newNode = new Node(); // utworzenie nowego obiektu struktury Node, newNode przechowuje adres tego obiektu

    // wypełnienie pola tego obiektu
    newNode->key = key; // key otrzymuje liczbe podana przez użytkownika
    newNode->data = data; // data otrzymuje tekst
    newNode->next = nullptr; // ustawiamy next na nullptr, bo nowy element nie ma jeszcze następnika

    // przypadek 1: lista jest pusta
    if (head == nullptr) { // sprawdzenie czy lista jest pusta
        head = newNode; // head przechowuje adres nowego obiektu struktury, który to adres jest przechowywany przez wskaźnik newNode
        lastAdded = head; // lastAdded przechowuje adres obiektu, którego adres przechowuje wskaźnik head
        // zatem oba wskaźniki przechowują ten sam adres, czyli wskazują na ten sam węzeł
        return;
    }
    
    // przypadek 2: dodawanie na początek listy
    if (key < head->key) {
        newNode->next = head;
        head = newNode;
        return;
    }

    // Szukanie odpowiedniego miejsca dla nowo dodanego elementu
    Node* temp = head;
    Node* before = nullptr;

    while (temp != nullptr && temp->key <= key) {
        before = temp;
        temp = temp->next;
    }

    // przypadek 3: dodawanie do środka listy
    if (temp != nullptr) {
        before->next = newNode;
        newNode->next = temp;
    }

    // przypadek 4: dodawanie na koniec listy
    else {
        before->next = newNode;
        lastAdded = newNode;
    }
}
void displayList() {
    Node* temp = head; // tworzymy wskaźnik temp, który początkowo przechowuje ten sam adres co wskaźnik head
    int i = 1;

    while (temp != nullptr) {
        cout << "Key: " << temp->key << ", Data: " << temp->data << endl;

        temp = temp->next; // do wskaźnika temp przypisujemy adres następnego węzła, przechowywany w polu wskaźnikowym next aktualnego węzła
        i++;
    }
}

int main() {
    int wybor;

    do {
        cout << "Linked list menu: " << endl;
        cout << "1 - add new element " << endl;
        cout << "2 - delete element " << endl;
        cout << "3 - show the list " << endl;
        cout << "4 - modify element " << endl;
        cout << "5 - list statistic " << endl;
        cout << "6 - search element " << endl;
        cout << "9 - exit " << endl;
        cout << "Type your choice: ";
      

        cin >> wybor;
        cout << endl;

        switch (wybor) {
        case 1: {
            int key;
            string data;

            cout << "Please write integer number: ";
            cin >> key;

            cout << "Please write radnom word: ";
            cin >> data;

            insertNode(key, data);

            break;
        }
        case 2: {
            DeleteElement();
            break;
        }
        case 3: {
            cout << "The entire list: " << endl;
            displayList();
            break;
        }
        case 4: {
            ModifyElement();
            break;
        }
        case 5: {
            ListStatistics();
            break;
              }
        case 6: {
            SearchElement();
            break;
        }
        case 9: {
            cout << "Exit program" << endl;
            break;
        }
        default: {
            cout << "Invalid option!" << endl;
            break;
        }
        }
    } while (wybor != 9);
}

void DeleteElement() {

    if (head == nullptr) {
        cout << "The list is empty!" << endl;
        return;
    }

    int deletee;

    displayList();

    cout << "Which element do you want to remove? ";
    cin >> deletee;

    Node* temp = head; // tworzymy wskaźnik temp, do którego przypisujemy adres pierwszego elementu listy, który jest przechowywany
    // przez wskaźnik head
    Node* before_delete = nullptr; // tworzymy wskaźnik before_delete i ustawiamy go na nullptr (będzie zapamiętywał adres 
    // elementu poprzedzającego ten, który będziemy usuwać

    for (int i = 1; i < deletee && temp != nullptr; i++) {
        before_delete = temp; // do wskaźnika before_delete przypisujemy adres przechowywany przez wsk temp 
        // = dwa wskaźniki przechowują ten sam adres
        temp = temp->next; // do wsk temp przypisujemy adres następnego węzła
    }

    if (deletee < 1 || temp == nullptr) {
        cout << "Invalid element number!" << endl;
        return;
    }
    Node* delete_element = temp; // tworzymy wskaźnik struktury Node o nazwie delete_element, który przechowuje adres tego samego węzła co temp

    // przypadek 1: usuwanie pierwszego i jedynego elementu
    if (head == delete_element && delete_element->next == nullptr) {
        head = nullptr;
        lastAdded = nullptr;
    }
    // przypadek 2: usuwanie pierwszego elementu, gdy istnieją kolejne
    else if (head == delete_element && delete_element->next != nullptr) {
        head = delete_element->next; // przypisanie wskaźnikowi head adresu następnego węzła, który znajduje się w
        // polu wskaźnikowym next usuwanego elementu
    }
    // przypadek 3: usuwanie ostatniego elementu
    else if (head != delete_element && delete_element->next == nullptr) {
        before_delete->next = nullptr;
        lastAdded = before_delete;
    }
    // przypadek 4: usuwanie elementu ze środka listy
    else if (head != delete_element && delete_element->next != nullptr) {
        before_delete->next = delete_element->next;
    }
    delete delete_element; // zwolnienie pamięci zajmowanej przez usuwany węzeł

    cout << "Element deleted successfully! " << endl;
}

void ModifyElement() {

    if (head == nullptr) {
        cout << "The list is empty! " << endl;
        return;
    }

    int modify;
    int key;
    string data;

    displayList();

    cout << "Which element do you want to modify? ";
    cin >> modify;

    Node* temp = head; // utworzenie wskaźnika temp, który przechwuje ten sam adres co wskaźnik head

    for (int i = 1; i < modify && temp != nullptr; i++) {
        temp = temp->next;
    }

    if (modify < 1 || temp == nullptr) {
        cout << "Invalid element number!" << endl;
        return;
    }

    cout << "Please write new integer number: ";
    cin >> key;

    cout << "Please write new word: ";
    cin >> data;

    temp->key = key;
    temp->data = data;

    cout << "Element modified successfully!" << endl;
}

void ListStatistics() {

    if (head == nullptr) {
        cout << "The list is empty! " << endl;
        return;
    }

    Node* temp = head;

    int count = 0;
    int sum = 0;

    
    int min = head->key; // utworzenie zmiennej min, której przypisujemy wartość pola key pierwszego węzła listy
    int max = head->key; // utworzenie zmiennej max, której przypisujemy wartość pola key pierwszego węzła listy

    while (temp != nullptr) {

        count++;
        sum += temp->key;

        if (temp->key < min) {
            min = temp->key;
        }
        if (temp->key > max) {
            max = temp->key;
        }
        
        temp = temp->next;
    }

    double avarage = static_cast<double>(sum) / count;

    cout << "Number of elements: " << count << endl;
    cout << "Sum: " << sum << endl;
    cout << "Average: " << avarage << endl;
    cout << "Minimum: " << min << endl;
    cout << "Maximum: " << max << endl;
    cout << endl;
}

Node* findNode(int key) {

    Node* temp = head;

    while (temp != nullptr) {

        if (temp->key == key) {
            return temp; // zwrócenie adresu pierwszego węzła, którego pole key ma szukaną wartość
        }

        temp = temp->next; // przejście do następnego węzła listy
    }
    return nullptr; // jeśli nie znaleziono elementu , to zwraca nullptr
}

void SearchElement() {
    int element;

    cout << "Which element do you want to find?: ";
    cin >> element;

    Node* found = findNode(element); // tworzenie wskaźnika found, który może przechowywać adres obiektu struktury Node,
    // jednocześnie wywołanie funkcji findNode() i przekazanie jej wartości zmiennej element

    if (found != nullptr) {
        cout << "Key: " << found->key << endl;
        cout << "Data: " << found->data << endl;
    }
    else {
        cout << "Element not found! " << endl;
    }
}
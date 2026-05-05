#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <iomanip>
#define NOMINMAX
#include <Windows.h>

using namespace std;

struct Book {
    string UDC;
    string author;
    string title;
    int year;
    int quantity;
    Book* next;
};



Book* createBookNode(string udc, string auth, string titl, int yr, int qty) {
    Book* newNode = new Book;
    newNode->UDC = udc;
    newNode->author = auth;
    newNode->title = titl;
    newNode->year = yr;
    newNode->quantity = qty;
    newNode->next = nullptr;
    return newNode;
}

void addBook(Book*& head, Book* newBook) {
    if (head == nullptr) {
        head = newBook;
    }
    else {
        Book* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newBook;
    }
}

bool deleteBook(Book*& head, string udcTarget) {
    if (head == nullptr) return false;

    if (head->UDC == udcTarget) {
        Book* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    Book* current = head;
    while (current->next != nullptr && current->next->UDC != udcTarget) {
        current = current->next;
    }

    if (current->next != nullptr) {
        Book* temp = current->next;
        current->next = current->next->next;
        delete temp;
        return true;
    }

    return false;
}

void clearList(Book*& head) {
    while (head != nullptr) {
        Book* temp = head;
        head = head->next;
        delete temp;
    }
}

void printList(Book* head) {
    if (head == nullptr) {
        cout << "Бібліотека порожня." << endl;
        return;
    }

    const int wUdc = 12;
    const int wAuth = 20;
    const int wTitle = 25;
    const int wYear = 6;
    const int wQty = 10;

    int totalWidth = wUdc + wAuth + wTitle + wYear + wQty + 12;

    cout << string(totalWidth, '-') << "\n";

    cout << left
        << setw(wUdc) << "УДК" << " | "
        << setw(wAuth) << "Автор" << " | "
        << setw(wTitle) << "Назва" << " | "
        << setw(wYear) << "Рік" << " | "
        << setw(wQty) << "Кількість" << "\n";

    cout << string(totalWidth, '-') << "\n";

    Book* current = head;
    while (current != nullptr) {
        string printUdc = current->UDC.length() > wUdc ? current->UDC.substr(0, wUdc - 2) + ".." : current->UDC;
        string printAuth = current->author.length() > wAuth ? current->author.substr(0, wAuth - 2) + ".." : current->author;
        string printTitle = current->title.length() > wTitle ? current->title.substr(0, wTitle - 2) + ".." : current->title;

        cout << left
            << setw(wUdc) << printUdc << " | "
            << setw(wAuth) << printAuth << " | "
            << setw(wTitle) << printTitle << " | "
            << setw(wYear) << current->year << " | "
            << setw(wQty) << current->quantity << "\n";

        current = current->next;
    }
    cout << string(totalWidth, '-') << "\n";
}

void sortListByUDC(Book* head) {
    if (head == nullptr || head->next == nullptr) return;

    bool swapped;
    Book* current;
    Book* lastPtr = nullptr;

    do {
        swapped = false;
        current = head;

        while (current->next != lastPtr) {
            if (current->UDC > current->next->UDC) {
                swap(current->UDC, current->next->UDC);
                swap(current->author, current->next->author);
                swap(current->title, current->next->title);
                swap(current->year, current->next->year);
                swap(current->quantity, current->next->quantity);
                swapped = true;
            }
            current = current->next;
        }
        lastPtr = current;
    } while (swapped);
}

// ================== ФУНКЦІЇ ВАРІАНТА (Взяття / Повернення) ==================

// Статуси для функції взяття книги
const int STATUS_NOT_FOUND = 0;
const int STATUS_NO_COPIES = 1;
const int STATUS_SUCCESS = 2;

// Функція взяття книги
int borrowBook(Book* head, string targetUDC) {
    Book* current = head;
    while (current != nullptr) {
        if (current->UDC == targetUDC) {
            if (current->quantity > 0) {
                current->quantity--;
                return STATUS_SUCCESS;
            }
            else {
                return STATUS_NO_COPIES;
            }
        }
        current = current->next;
    }
    return STATUS_NOT_FOUND;
}

// Функція повернення книги
bool returnBook(Book* head, string targetUDC) {
    Book* current = head;
    while (current != nullptr) {
        if (current->UDC == targetUDC) {
            current->quantity++;
            return true;
        }
        current = current->next;
    }
    return false;
}

// ================== ФАЙЛОВІ ОПЕРАЦІЇ ==================

bool saveToFile(Book* head, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) return false;

    Book* current = head;
    while (current != nullptr) {
        file << current->UDC << endl;
        file << current->author << endl;
        file << current->title << endl;
        file << current->year << endl;
        file << current->quantity << endl;
        current = current->next;
    }
    file.close();
    return true;
}

bool loadFromFile(Book*& head, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    clearList(head);

    string udc, author, title, yearStr, qtyStr;
    int year, qty;

    while (getline(file, udc)) {
        getline(file, author);
        getline(file, title);
        getline(file, yearStr);
        getline(file, qtyStr);

        year = stoi(yearStr);
        qty = stoi(qtyStr);

        Book* newBook = createBookNode(udc, author, title, year, qty);
        addBook(head, newBook);
    }
    file.close();
    return true;
}

int getValidInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        else {
            cout << "Помилка: введіть коректне число!\n";
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Book* libraryList = nullptr;
    int choice;
    string filename, udc, author, title;
    int year, qty, status;

    do {
        cout << "\n=========== МЕНЮ БІБЛІОТЕКИ ===========" << endl;
        cout << "1. Додати нову книгу" << endl;
        cout << "2. Вилучити книгу за УДК" << endl;
        cout << "3. Переглянути всі книги" << endl;
        cout << "4. Відсортувати книги за УДК" << endl;
        cout << "5. Взяти книгу (зменшити кількість)" << endl;
        cout << "6. Повернути книгу (збільшити кількість)" << endl;
        cout << "7. Зберегти базу у файл" << endl;
        cout << "8. Завантажити базу з файлу" << endl;
        cout << "0. Вийти" << endl;
        choice = getValidInt("Ваш вибір: ");

        switch (choice) {
        case 1:
            cout << "Введіть УДК: ";
            getline(cin, udc);
            cout << "Введіть автора: ";
            getline(cin, author);
            cout << "Введіть назву: ";
            getline(cin, title);
            year = getValidInt("Введіть рік видання: ");
            qty = getValidInt("Введіть кількість екземплярів: ");

            addBook(libraryList, createBookNode(udc, author, title, year, qty));
            cout << "Книгу успішно додано!\n";
            break;

        case 2:
            cout << "Введіть УДК книги для вилучення: ";
            getline(cin, udc);
            if (deleteBook(libraryList, udc)) cout << "Книгу вилучено.\n";
            else cout << "Книгу з таким УДК не знайдено.\n";
            break;

        case 3:
            printList(libraryList);
            break;

        case 4:
            sortListByUDC(libraryList);
            cout << "Список відсортовано за УДК.\n";
            break;

        case 5:
            cout << "Введіть УДК книги, яку хочете взяти: ";
            getline(cin, udc);
            status = borrowBook(libraryList, udc);
            if (status == STATUS_SUCCESS) {
                cout << "Книгу успішно видано читачу.\n";
            }
            else if (status == STATUS_NO_COPIES) {
                cout << "Книга є в базі, але наразі всі екземпляри видані (немає в наявності).\n";
            }
            else {
                cout << "Книги з таким УДК не існує в бібліотеці.\n";
            }
            break;

        case 6:
            cout << "Введіть УДК книги, яку повертають: ";
            getline(cin, udc);
            if (returnBook(libraryList, udc)) cout << "Книгу успішно повернуто в бібліотеку.\n";
            else cout << "Помилка: такої книги не було в нашій базі.\n";
            break;

        case 7:
            cout << "Введіть ім'я файлу для збереження (напр., library.txt): ";
            getline(cin, filename);
            if (saveToFile(libraryList, filename)) cout << "Дані успішно збережено.\n";
            else cout << "Помилка при створенні файлу.\n";
            break;

        case 8:
            cout << "Введіть ім'я файлу для завантаження: ";
            getline(cin, filename);
            if (loadFromFile(libraryList, filename)) cout << "Дані успішно завантажено.\n";
            else cout << "Файл не знайдено або помилка читання.\n";
            break;

        case 0:
            clearList(libraryList);
            cout << "Роботу завершено. Пам'ять очищено.\n";
            break;

        default:
            cout << "Невірний вибір пункту меню.\n";
        }
    } while (choice != 0);

    return 0;
}
#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include "../main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest
{
    TEST_CLASS(LibraryListTests)
    {
    public:

        // Тест 1: Перевірка додавання та вилучення книги
        TEST_METHOD(TestAddAndDeleteBook)
        {
            // Arrange
            Book* head = nullptr;
            addBook(head, createBookNode("004.4", "Шевченко Т.Г.", "Кобзар", 2020, 5));
            addBook(head, createBookNode("005.1", "Франко І.Я.", "Каменярі", 2018, 3));

            // Assert: Перевіряємо, чи книги додались і зв'язались
            Assert::IsNotNull(head);
            Assert::AreEqual(string("004.4"), head->UDC);
            Assert::IsNotNull(head->next);
            Assert::AreEqual(string("005.1"), head->next->UDC);

            // Act: Вилучаємо першу книгу ("004.4")
            bool isDeleted = deleteBook(head, "004.4");

            // Assert: Перевіряємо, чи успішно вилучено і чи змістився head
            Assert::IsTrue(isDeleted);
            Assert::AreEqual(string("005.1"), head->UDC);

            // Act: Пробуємо вилучити книгу, якої не існує
            bool isDeletedFake = deleteBook(head, "999.9");
            Assert::IsFalse(isDeletedFake);

            clearList(head);
        }

        // Тест 2: Завдання варіанта (Взяття та повернення книги)
        TEST_METHOD(TestBorrowAndReturnBook)
        {
            // Arrange
            Book* head = nullptr;
            // Додаємо книгу з кількістю рівно 1
            addBook(head, createBookNode("111.1", "Автор", "Назва", 2000, 1));

            // Act 1: Успішне взяття книги
            int status1 = borrowBook(head, "111.1");
            Assert::AreEqual(2, status1); // 2 == STATUS_SUCCESS
            Assert::AreEqual(0, head->quantity); // Кількість має стати 0

            // Act 2: Спроба взяти книгу, якої більше немає в наявності
            int status2 = borrowBook(head, "111.1");
            Assert::AreEqual(1, status2); // 1 == STATUS_NO_COPIES

            // Act 3: Спроба взяти книгу з неіснуючим УДК
            int status3 = borrowBook(head, "999.9");
            Assert::AreEqual(0, status3); // 0 == STATUS_NOT_FOUND

            // Act 4: Успішне повернення книги
            bool isReturned = returnBook(head, "111.1");
            Assert::IsTrue(isReturned);
            Assert::AreEqual(1, head->quantity); // Кількість має знову стати 1

            // Act 5: Повернення книги, якої ніколи не було в базі
            bool isReturnedFake = returnBook(head, "999.9");
            Assert::IsFalse(isReturnedFake);

            clearList(head);
        }

        // Тест 3: Перевірка сортування списку за УДК
        TEST_METHOD(TestSortListByUDC)
        {
            // Arrange
            Book* head = nullptr;
            addBook(head, createBookNode("C300", "Автор3", "Книга3", 2023, 1));
            addBook(head, createBookNode("A100", "Автор1", "Книга1", 2021, 1));
            addBook(head, createBookNode("B200", "Автор2", "Книга2", 2022, 1));

            // Act
            sortListByUDC(head);

            // Assert: Перевіряємо, чи відсортовано за алфавітом (A -> B -> C)
            Assert::AreEqual(string("A100"), head->UDC);
            Assert::AreEqual(string("B200"), head->next->UDC);
            Assert::AreEqual(string("C300"), head->next->next->UDC);

            clearList(head);
        }

        // Тест 4: Перевірка очищення пам'яті
        TEST_METHOD(TestClearList)
        {
            // Arrange
            Book* head = nullptr;
            addBook(head, createBookNode("1", "А", "Н", 2000, 1));
            addBook(head, createBookNode("2", "А", "Н", 2000, 1));

            // Act
            clearList(head);

            // Assert
            Assert::IsNull(head); // Вказівник на початок має стати nullptr
        }
    };
}
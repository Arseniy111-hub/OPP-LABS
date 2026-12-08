#define _CRT_SECURE_NO_WARNINGS

#include <cstdio>    // printf, puts, fgets, sscanf
#include <cstring>   // strlen, strcpy, strcmp, strcspn
#include <list>      // std::list
#include <windows.h> // SetConsoleCP, SetConsoleOutputCP


// Записи списков (создаются оператором new, удаляются оператором delete)

struct BookRecord {
    char title[81];   // название_книги
    int total;        // количество_экземпляров_в_библиотеке
};

struct AuthorRecord {
    char code[4];     // шифр_автора (3 символа + '\0')
    char name[41];    // фамилия_И.О.
};

struct IndexRecord {
    char authorCode[4];   // шифр_автора
    BookRecord* book;     // индекс_книги — указатель на запись в списке книг
    int onShelf;          // количество_экземпляров_на_полке
};


// Класс 1: СПИСОК КНИГ

class BookList {
private:
    std::list<BookRecord*> records;   // набор_записей_о_книгах

public:
    // создание_пустого_списка_книг (конструктор)
    BookList() {}

    // аннулирование_списка_книг (деструктор)
    ~BookList() {
        std::list<BookRecord*>::iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            delete* it;
        }
        records.clear();
    }

    // добавление_книги_в_список (возвращает индекс_книги)
    BookRecord* AddBook(const char* title, int total) {
        BookRecord* record = new BookRecord;
        strcpy(record->title, title);
        record->total = total;
        records.push_back(record);
        return record;
    }

    // поиск_книги_по_названию (NULL, если книги нет)
    BookRecord* FindByTitle(const char* title) const {
        std::list<BookRecord*>::const_iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            if (strcmp((*it)->title, title) == 0) {
                return *it;
            }
        }
        return NULL;
    }

    // получение_названия_книги_по_индексу
    const char* GetTitle(const BookRecord* book) const {
        return book->title;
    }

    // получение_количества_экземпляров_книги_по_индексу
    int GetTotal(const BookRecord* book) const {
        return book->total;
    }
};


// Класс 2: СПИСОК АВТОРОВ

class AuthorList {
private:
    std::list<AuthorRecord*> records;   // набор_записей_об_авторах

public:
    // создание_пустого_списка_авторов (конструктор)
    AuthorList() {}

    // аннулирование_списка_авторов (деструктор)
    ~AuthorList() {
        std::list<AuthorRecord*>::iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            delete* it;
        }
        records.clear();
    }

    // добавление_автора_в_список
    void AddAuthor(const char* code, const char* name) {
        std::list<AuthorRecord*>::iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            if (strcmp((*it)->code, code) == 0) {
                throw "Автор с таким шифром уже есть";
            }
        }
        AuthorRecord* record = new AuthorRecord;
        strcpy(record->code, code);
        strcpy(record->name, name);
        records.push_back(record);
    }

    // получение_шифра_автора_по_фамилии (NULL, если автора нет)
    const char* GetCodeByName(const char* name) const {
        std::list<AuthorRecord*>::const_iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            if (strcmp((*it)->name, name) == 0) {
                return (*it)->code;
            }
        }
        return NULL;
    }

    // получение_фамилии_автора_по_шифру (NULL, если автора нет)
    const char* GetNameByCode(const char* code) const {
        std::list<AuthorRecord*>::const_iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            if (strcmp((*it)->code, code) == 0) {
                return (*it)->name;
            }
        }
        return NULL;
    }

    // вывод_списка_авторов
    void Print() const {
        if (records.empty()) {
            puts("Список авторов пуст.");
            return;
        }
        puts("Авторы:");
        std::list<AuthorRecord*>::const_iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            printf("%s | %s\n", (*it)->code, (*it)->name);
        }
    }
};


// Класс 3: СПИСОК ИНДЕКСНЫХ ЗАПИСЕЙ

class IndexList {
private:
    std::list<IndexRecord*> records;   // набор_индексных_записей

public:
    // создание_пустого_списка_индексных_записей (конструктор)
    IndexList() {}

    // аннулирование_списка_индексных_записей (деструктор)
    ~IndexList() {
        std::list<IndexRecord*>::iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            delete* it;
        }
        records.clear();
    }

    // добавление_индексной_записи
    void AddIndexRecord(const char* authorCode, BookRecord* book, int onShelf) {
        IndexRecord* record = new IndexRecord;
        strcpy(record->authorCode, authorCode);
        record->book = book;
        record->onShelf = onShelf;
        records.push_back(record);
    }

    // уменьшение_количества_экземпляров_на_полке_по_индексу_книги (выдача)
    void DecreaseOnShelf(const BookRecord* book) {
        std::list<IndexRecord*>::iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            if ((*it)->book == book) {
                if ((*it)->onShelf == 0) {
                    throw "Все экземпляры книги выданы";
                }
                (*it)->onShelf--;
                return;
            }
        }
        throw "Книга не зарегистрирована";
    }

    // увеличение_количества_экземпляров_на_полке_по_индексу_книги (возврат)
    void IncreaseOnShelf(const BookRecord* book) {
        std::list<IndexRecord*>::iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            if ((*it)->book == book) {
                (*it)->onShelf++;
                return;
            }
        }
        throw "Книга не зарегистрирована";
    }

    // вывод_всех_произведений_с_авторами_и_количеством_экземпляров
    void PrintAllWorks(const BookList& books, const AuthorList& authors) const {
        if (records.empty()) {
            puts("В библиотеке нет книг.");
            return;
        }
        puts("Название | Автор | В библиотеке | На полке");
        std::list<IndexRecord*>::const_iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            printf("%s | %s | %d | %d\n",
                books.GetTitle((*it)->book),
                authors.GetNameByCode((*it)->authorCode),
                books.GetTotal((*it)->book),
                (*it)->onShelf);
        }
    }

    // вывод_произведений_автора_стоящих_на_полках
    void PrintAuthorWorksOnShelf(const char* authorCode, const BookList& books) const {
        bool found = false;
        std::list<IndexRecord*>::const_iterator it;
        for (it = records.begin(); it != records.end(); ++it) {
            if (strcmp((*it)->authorCode, authorCode) == 0 && (*it)->onShelf > 0) {
                printf("%s | на полке: %d\n",
                    books.GetTitle((*it)->book), (*it)->onShelf);
                found = true;
            }
        }
        if (!found) {
            puts("На полках произведений этого автора нет.");
        }
    }
};


// Основная программа

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // 1. Создать списки конструкторами по умолчанию.
    BookList books;
    AuthorList authors;
    IndexList indexes;

    // Демонстрационные данные: заполняем библиотеку при запуске
    authors.AddAuthor("TLN", "Толстой Л.Н.");
    authors.AddAuthor("PUS", "Пушкин А.С.");
    authors.AddAuthor("DOS", "Достоевский Ф.М.");

    BookRecord* book = books.AddBook("Война и мир", 3);
    indexes.AddIndexRecord("TLN", book, 3);

    book = books.AddBook("Анна Каренина", 2);
    indexes.AddIndexRecord("TLN", book, 2);

    book = books.AddBook("Евгений Онегин", 1);
    indexes.AddIndexRecord("PUS", book, 1);

    book = books.AddBook("Преступление и наказание", 2);
    indexes.AddIndexRecord("DOS", book, 2);

    char line[256];   // буфер ввода строки с клавиатуры
    int choice = -1;

    while (choice != 0) {
        puts("\n1 - поступление новой книги");
        puts("2 - выдача книги");
        puts("3 - возврат книги");
        puts("4 - все произведения");
        puts("5 - авторы");
        puts("6 - произведения автора на полках");
        puts("0 - выход");

        try {
            // 2. Меню.
            printf("Выберите пункт: ");
            if (fgets(line, 256, stdin) == NULL) {
                throw "Ошибка ввода";
            }
            if (sscanf(line, "%d", &choice) != 1) {
                choice = -1;
                throw "Нужно ввести целое число";
            }

            if (choice == 1) {
                // 3. Поступление новой книги.
                char title[256];
                char name[256];
                char code[256];
                int count;

                printf("Название книги: ");
                if (fgets(title, 256, stdin) == NULL) {
                    throw "Ошибка ввода";
                }
                title[strcspn(title, "\n")] = '\0';   // убираем '\n'
                if (title[0] == '\0' || strlen(title) > 80) {
                    throw "Название должно содержать от 1 до 80 символов";
                }
                if (books.FindByTitle(title) != NULL) {
                    throw "Такая книга уже зарегистрирована";
                }

                printf("Количество экземпляров: ");
                if (fgets(line, 256, stdin) == NULL) {
                    throw "Ошибка ввода";
                }
                if (sscanf(line, "%d", &count) != 1 || count <= 0) {
                    throw "Количество должно быть положительным целым числом";
                }

                printf("Фамилия автора (Фамилия И.О.): ");
                if (fgets(name, 256, stdin) == NULL) {
                    throw "Ошибка ввода";
                }
                name[strcspn(name, "\n")] = '\0';
                if (name[0] == '\0' || strlen(name) > 40) {
                    throw "Фамилия должна содержать от 1 до 40 символов";
                }

                const char* authorCode = authors.GetCodeByName(name);
                if (authorCode == NULL) {
                    // автора ещё нет: вводим шифр и добавляем в список авторов
                    printf("Шифр нового автора (3 символа): ");
                    if (fgets(code, 256, stdin) == NULL) {
                        throw "Ошибка ввода";
                    }
                    code[strcspn(code, "\n")] = '\0';
                    if (strlen(code) != 3) {
                        throw "Шифр автора должен состоять из 3 символов";
                    }
                    authors.AddAuthor(code, name);
                    authorCode = authors.GetCodeByName(name);
                }

                BookRecord* book = books.AddBook(title, count);
                indexes.AddIndexRecord(authorCode, book, count);
                puts("Книга зарегистрирована.");
            }
            else if (choice == 2 || choice == 3) {
                // 4, 5. Выдача (2) или возврат (3) книги.
                char title[256];
                printf("Название книги: ");
                if (fgets(title, 256, stdin) == NULL) {
                    throw "Ошибка ввода";
                }
                title[strcspn(title, "\n")] = '\0';
                BookRecord* book = books.FindByTitle(title);
                if (book == NULL) {
                    throw "Книга не найдена";
                }
                if (choice == 2) {
                    indexes.DecreaseOnShelf(book);
                    puts("Книга выдана.");
                }
                else {
                    indexes.IncreaseOnShelf(book);
                    puts("Книга возвращена.");
                }
            }
            else if (choice == 4) {
                // 6. Все произведения.
                indexes.PrintAllWorks(books, authors);
            }
            else if (choice == 5) {
                // 7. Авторы.
                authors.Print();
            }
            else if (choice == 6) {
                // 8. Произведения автора на полках.
                char name[256];
                printf("Фамилия автора (Фамилия И.О.): ");
                if (fgets(name, 256, stdin) == NULL) {
                    throw "Ошибка ввода";
                }
                name[strcspn(name, "\n")] = '\0';
                const char* authorCode = authors.GetCodeByName(name);
                if (authorCode == NULL) {
                    throw "Автор не найден";
                }
                indexes.PrintAuthorWorksOnShelf(authorCode, books);
            }
            else if (choice != 0) {
                throw "Нет такого пункта меню";
            }
        }
        catch (const char* message) {
            printf("Ошибка: %s\n", message);
            
        }
        catch (...) {
            printf("Неопределенная ошибка");

        }
        
    }

    // 10. Завершить выполнение (деструкторы освобождают память).
    return 0;
}
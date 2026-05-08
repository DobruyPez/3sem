using System;

public partial class Book
{
    // Поля класса
    private static int objectCount = 0;  // Статическое поле для подсчета объектов
    private readonly int id;             // Поле только для чтения (ID)
    private const string defaultBinding = "Мягкий переплет";  // Поле-константа

    private string title;
    private string[] authors;
    private string publisher;
    private int year;
    private int pages;
    private decimal price;
    private string bindingType;

    // Свойства для доступа к полям
    public string Title
    {
        get => title;
        set => title = value;
    }

    public string[] Authors
    {
        get => authors;
        set => authors = value ?? throw new ArgumentNullException("Authors cannot be null");
    }

    public string Publisher
    {
        get => publisher;
        set => publisher = value ?? throw new ArgumentNullException("Publisher cannot be null");
    }

    public int Year
    {
        get => year;
        set
        {
            if (value > 0)
                year = value;
            else
                throw new ArgumentOutOfRangeException("Year must be positive");
        }
    }

    public int Pages
    {
        get => pages;
        set
        {
            if (value > 0)
                pages = value;
            else
                throw new ArgumentOutOfRangeException("Pages must be positive");
        }
    }

    public decimal Price
    {
        get => price;
        set
        {
            if (value >= 0)
                price = value;
            else
                throw new ArgumentOutOfRangeException("Price must be non-negative");
        }
    }

    public string BindingType
    {
        get => bindingType;
        set => bindingType = value;
    }
    public int ID
    {
        get => id;
    }

    // Статический конструктор (конструктор типа)
    static Book()
    {
        Console.WriteLine("Статический конструктор вызван.");
    }

    // Закрытый конструктор
    private Book()
    {
        Console.WriteLine("Закрытый конструктор вызван.");
    }

    // Конструктор по умолчанию
    public Book(string title, string[] authors, string publisher, int year, int pages, decimal price)
        : this(title, authors, publisher, year, pages, price, defaultBinding) { }

    // Конструктор с параметрами
    public Book(string title, string[] authors, string publisher, int year, int pages, decimal price, string bindingType)
    {
        this.title = title;
        this.authors = authors;
        this.publisher = publisher;
        Year = year;
        Pages = pages;
        Price = price;
        BindingType = bindingType;

        id = this.GetHashCode();
        objectCount++;
    }

    // Метод с использованием ref и out параметров
    public void SetDiscount(ref decimal price, out decimal discountPrice)
    {
        discountPrice = price * 0.9m;  // 10% скидка
        price = discountPrice;
    }

    // Статический метод для вывода информации о классе
    public static void PrintClassInfo()
    {
        Console.WriteLine($"Количество созданных объектов: {objectCount}");
    }

    // Переопределение методов Object
    public override bool Equals(object obj)
    {
        if (obj is Book otherBook)
        {
            return title == otherBook.title &&
                   year == otherBook.year &&
                   publisher == otherBook.publisher;
        }
        return false;
    }

    public override int GetHashCode()
    {
        return (title, year, publisher).GetHashCode();
    }

    public override string ToString()
    {
        return $"ID: {id}, Название: {title}, Авторы: {string.Join(", ", authors)}, Издательство: {publisher}, Год: {year}, Страниц: {pages}, Цена: {price}, Переплет: {bindingType}";
    }
}

// Вторая часть класса (partial)
public partial class Book
{
    // Вызов закрытого конструктора
    public static Book CreateEmptyBook()
    {
        return new Book();
    }
}

// Пример использования
class Program
{
    static void Main(string[] args)
    {
        Book.PrintClassInfo();

        Book book1 = new Book("Название 1", new[] { "Автор 1", "Автор 0" }, "Издательство 1", 2024, 300, 500m);
        Book book2 = new Book("Название 2", new[] { "Автор 2" }, "Издательство 2", 2000, 200, 300m, "Твердый переплет");

        Console.WriteLine(book1.ToString());
        Console.WriteLine(book2);
        Console.WriteLine(book2.ID);

        // Сравнение объектов
        Console.WriteLine(book1.Equals(book2));

        // Использование ref и out
        decimal price = 600m;
        book1.SetDiscount(ref price, out decimal discountPrice);
        Console.WriteLine($"Цена со скидкой: {discountPrice}");

        // Создание массива объектов
        Book[] books = { book1, book2 };

        // Вывод книг заданного автора
        string searchAuthor = "Автор 1";
        foreach (var book in books)
        {
            if (Array.Exists(book.Authors, author => author == searchAuthor))
            {
                Console.WriteLine($"Книга автора {searchAuthor}: {book.Title}");
            }
        }

        // Вывод книг, выпущенных после заданного года
        int searchYear = 2005;
        foreach (var book in books)
        {
            if (book.Year > searchYear)
            {
                Console.WriteLine($"Книга, выпущенная после {searchYear}: {book.Title}");
            }
        }

        // Создание и вывод анонимного типа
        var anonymousBook = new { Title = "Название 3", Author = "Автор 3", Price = 250m };
        Console.WriteLine($"Анонимная книга: {anonymousBook.Title}, Автор: {anonymousBook.Author}, Цена: {anonymousBook.Price}");
    }
}

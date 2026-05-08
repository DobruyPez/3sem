using Microsoft.VisualBasic;
using System;
using System.Collections.Generic;
using System.IO;
using Newtonsoft.Json;
using System.Globalization;
using System.Diagnostics;

interface ICloneable
{
    bool DoClone();
}

public abstract class BaseClone
{
    public abstract bool DoClone();
}

public abstract class Product : BaseClone
{
    public string Name { get; set; }
    public double Price { get; set; }

    public Product(string name, double price)
    {
        Name = name;
        Price = price;
        if (price < 0)
            throw new InvalidDataException("Product: price can not be < 0");
    }

    public override string ToString()
    {
        return $"Product: {Name}, Price: {Price}";
    }

    public override bool DoClone()
    {
        Console.WriteLine("Cloning product...");
        return true;
    }
}

class Technology : Product
{
    public Technology(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Technology: {Name}, Price: {Price}";
    }
}

class PrintingDevice : Technology, ICloneable
{
    public PrintingDevice(string name, double price) : base(name, price) { }

    bool ICloneable.DoClone()
    {
        Console.WriteLine("Cloning printing device...");
        return true;
    }

    public override string ToString()
    {
        return $"Printing Device: {Name}, Price: {Price}";
    }
}

class Scanner : PrintingDevice
{
    public Scanner(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Scanner: {Name}, Price: {Price}";
    }
}

class Computer : Technology
{
    public Computer(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Computer: {Name}, Price: {Price}";
    }
}

sealed class Tablet : Computer
{
    public Tablet(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Tablet: {Name}, Price: {Price}";
    }
}

class Printer
{
    public void IAmPrinting(BaseClone obj)
    {
        Console.WriteLine(obj.ToString());
    }
}

public abstract class Book : Product
{
    public PublicationDate PublishDate { get; set; }
    public PublicationType Type { get; set; } = PublicationType.Book;

    public Book(string name, double price, PublicationDate publishDate)
        : base(name, price)
    {
        if (publishDate.Year < 1 || publishDate.Month > 12 || publishDate.Month < 1 || publishDate.Day < 1 || publishDate.Day > 30)
            throw new InvalidDataException("Book: invalid date");

        PublishDate = publishDate;

    }
}

public class Novel : Book
{
    public Novel(string name, double price, PublicationDate publishDate)
        : base(name, price, publishDate) {}
    public override string ToString()
    {
        return $"{Type}: {Name}, Price: {Price}, Publish Date: {PublishDate}";
    }
}

public enum PublicationType
{
    Book,
    Magazine,
    Textbook
}

public struct PublicationDate
{
    public int Year { get; }
    public int Month { get; }
    public int Day { get; }

    public PublicationDate(int year, int month, int day)
    {
        Year = year;
        Month = month;
        Day = day;
    }

    public override string ToString() => $"{Day}/{Month}/{Year}";

    public int Compare(PublicationDate other)
    {
        if (Year != other.Year)
            return Year.CompareTo(other.Year);
        if (Month != other.Month)
            return Month.CompareTo(other.Month);
        return Day.CompareTo(other.Day);
    }

    public static bool operator <(PublicationDate left, PublicationDate right) => left.Compare(right) < 0;
    public static bool operator >(PublicationDate left, PublicationDate right) => left.Compare(right) > 0;
    public static bool operator <=(PublicationDate left, PublicationDate right) => left.Compare(right) <= 0;
    public static bool operator >=(PublicationDate left, PublicationDate right) => left.Compare(right) >= 0;
    public static bool operator ==(PublicationDate left, PublicationDate right) => left.Compare(right) == 0;
    public static bool operator !=(PublicationDate left, PublicationDate right) => left.Compare(right) != 0;

    public override bool Equals(object? obj) => obj is PublicationDate other && Compare(other) == 0;
    public override int GetHashCode() => HashCode.Combine(Year, Month, Day);
}

public class LibraryContainer
{
    private List<Book> items = new List<Book>();

    public void Add(Book item) => items.Add(item);
    public void Remove(Book item) => items.Remove(item);
    public Book Get(int index)
    {
        if (index < 0 || index >= items.Count)
            throw new IndexOutOfBoundsException("LibraryContainer: Get: index out of bounds");
        return items[index];
    } 
    public void Set(int index, Book item)
    {
        if (index < 0 || index >= items.Count)
            throw new IndexOutOfBoundsException("LibraryContainer: Set: index out of bounds");
        items[index] = item;
    }

    public int CountTextbooks() => items.Count(b => b.Type == PublicationType.Textbook);

    public double CalculateTotalCost()
    {
        double totalCost = 0;
        foreach (var item in items)
        {
            totalCost += item.Price;
        }
        return totalCost;
    }

    public void DisplayAll()
    {
        foreach (var item in items)
        {
            Console.WriteLine(item.ToString());
        }
    }

    public void DisplayBooksAfterYear(int year)
    {
        if (year < 1)
            throw new InvalidDataException("LibraryContainer: DisplayBooksAfterYear: invalid year");
        foreach (var item in items)
        {
            if (item.PublishDate.Year >= year) Console.WriteLine(item.ToString());
        }
    }

    public void InitializeFromTextFile(string filePath)
    {
        if (!File.Exists(filePath))
            throw new FileProcessingException($"LibraryContainer: InitializeFromTextFile: File not found: \n{filePath}");
        using (StreamReader sr = new StreamReader(filePath))
        {
            string line;
            while ((line = sr.ReadLine()) != null)
            {
                var data = line.Split(',');
                if (data.Length >= 3)
                {
                    string name = data[0];
                    double price = double.Parse(data[1], CultureInfo.InvariantCulture);
                    var dateParts = data[2].Split('/');
                    var publishDate = new PublicationDate(
                        int.Parse(dateParts[2]),
                        int.Parse(dateParts[1]),
                        int.Parse(dateParts[0])
                    );

                    Add(new Novel(name, price, publishDate));
                }
            }
        }
    }

    public void InitializeFromJsonFile(string filePath)
    {
        if (!File.Exists(filePath))
            throw new FileProcessingException($"LibraryContainer: InitializeFromJsonFile: File not found: \n{filePath}");
        string json = File.ReadAllText(filePath);
        var books = JsonConvert.DeserializeObject<List<Novel>>(json);
        if (books != null)
        {
            foreach (var book in books)
            {
                Add(book);
            }
        }
    }
}

class Program
{       
    static void Main()
    {
        ILogger logger1;
        ILogger logger2;
        Console.WriteLine("5lab with logging");
        logger1 = new ConsoleLogger();
        logger2 = new FileLogger("D:\\laby\\3_sem\\oop\\6lab\\log.txt");
        try
        {
            var library = new LibraryContainer();
            Product scanner = new Scanner("HP Scanner", -150.99);
            Product tablet = new Tablet("iPad", 499.99);
            Product computer = new Computer("Dell PC", 999.99);

            library.Add(new Novel("Introduction to Programming", 45.99, new PublicationDate(2020, 1, 15)));
            library.Add(new Novel("1984", 111.11, new PublicationDate(2020, 05, 13)));
            library.Add(new Novel("Physics", 35.50, new PublicationDate(2018, 6, 10)) { Type = PublicationType.Textbook });
            library.Add(new Novel("heroes never die!!!", 50.11, new PublicationDate(2005, 11, 09)) { Type = PublicationType.Magazine });

            Console.WriteLine("//4");
            // Использование интерфейса ICloneable и абстрактного класса BaseClone
            BaseClone clonedScanner = (BaseClone)scanner;
            clonedScanner.DoClone();

            ICloneable cloneableDevice = new PrintingDevice("Epson Printer", 299.99);
            cloneableDevice.DoClone();

            // Работа с объектами через ссылки на абстрактные классы
            Printer printer = new Printer();
            printer.IAmPrinting(scanner);
            printer.IAmPrinting(tablet);
            printer.IAmPrinting(computer);

            // Проверка типов объектов через операторы is или as
            if (tablet is Tablet)
            {
                Console.WriteLine("This is a Tablet.");
            }

            Computer? maybeComputer = scanner as Computer;
            if (maybeComputer == null)
            {
                Console.WriteLine("Scanner is not a Computer.");
            }

            Console.WriteLine("//5");
            // Вывод книг после определенного года
            Console.WriteLine("Books published after 2019:");
            library.DisplayBooksAfterYear(2019);

            // Подсчет учебников
            Console.WriteLine($"Total number of textbooks: {library.CountTextbooks()}");

            // Подсчет общей стоимости
            Console.WriteLine($"Total cost of all publications: {library.CalculateTotalCost()}");

            var libraryTxt = new LibraryContainer();
            var libraryJson = new LibraryContainer();

            libraryTxt.InitializeFromTextFile("D:\\laby\\3_sem\\oop\\4lab\\test.txt");
            libraryJson.InitializeFromJsonFile("D:\\laby\\3_sem\\oop\\4lab\\test.json");

            Console.WriteLine();
            Console.WriteLine("from test.txt");
            libraryTxt.DisplayAll();

            Console.WriteLine();
            Console.WriteLine("from test.json");
            libraryJson.DisplayAll();
        }
        catch (Exception ex)
        {
            logger1.Log(ex.Message);
            logger2.Log(ex.Message);
        }
        finally
        {
            int value = 10;
            Debug.Assert(value > 0, "Value must be greater than zero.");

            //logger2.Log("Exception handling completed.");
            logger1.Log("File: Exception handling completed.");
            logger1.Log("Console: Exception handling completed.");
        }
    }       
}
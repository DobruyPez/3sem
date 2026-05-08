using Microsoft.VisualBasic;
using System;
using System.Collections.Generic;
using System.IO;
using Newtonsoft.Json;
using System.Globalization;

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
        PublishDate = publishDate;
    }
}

public partial class Novel : Book
{
    public Novel(string name, double price, PublicationDate publishDate)
        : base(name, price, publishDate)
    {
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
}

public class LibraryContainer
{
    private List<Book> items = new List<Book>();

    public void Add(Book item) => items.Add(item);
    public void Remove(Book item) => items.Remove(item);
    public Book Get(int index) => items[index];
    public void Set(int index, Book item) => items[index] = item;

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
        foreach (var item in items)
        {
            if (item.PublishDate.Year >= year) Console.WriteLine(item.ToString());
        }
    }

    public void InitializeFromTextFile(string filePath)
    {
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
    static void Main(string[] args)
    {
        var library = new LibraryContainer();
        Product scanner = new Scanner("HP Scanner", 150.99);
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
}
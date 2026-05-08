using System;

// Интерфейс ICloneable
interface ICloneable
{
    bool DoClone();
}

// Абстрактный класс BaseClone
abstract class BaseClone
{
    public abstract bool DoClone();
}

// Абстрактный класс Product
abstract class Product : BaseClone
{
    public string Name { get; set; }
    public double Price { get; set; }

    public Product(string name, double price)
    {
        Name = name;
        Price = price;
    }

    // Переопределение ToString()
    public override string ToString()
    {
        return $"Product: {Name}, Price: {Price}";
    }

    // Реализация метода из BaseClone
    public override bool DoClone()
    {
        Console.WriteLine("Cloning product...");
        return true;
    }
}

// Класс Technology
class Technology : Product
{
    public Technology(string name, double price) : base(name, price) { }

    // Переопределение ToString()
    public override string ToString()
    {
        return $"Technology: {Name}, Price: {Price}";
    }
}

// Класс PrintingDevice
class PrintingDevice : Technology, ICloneable
{
    public PrintingDevice(string name, double price) : base(name, price) { }

    // Реализация интерфейса ICloneable
    bool ICloneable.DoClone()
    {
        Console.WriteLine("Cloning printing device...");
        return true;
    }

    // Переопределение ToString()
    public override string ToString()
    {
        return $"Printing Device: {Name}, Price: {Price}";
    }
}

// Класс Scanner
class Scanner : PrintingDevice
{
    public Scanner(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Scanner: {Name}, Price: {Price}";
    }
}

// Класс Computer
class Computer : Technology
{
    public Computer(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Computer: {Name}, Price: {Price}";
    }
}

// Sealed класс Tablet
sealed class Tablet : Computer
{
    public Tablet(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Tablet: {Name}, Price: {Price}";
    }
}

// Класс Printer с полиморфным методом IAmPrinting
class Printer
{
    public void IAmPrinting(BaseClone obj)
    {
        Console.WriteLine(obj.ToString());
    }
}

// Демонстрационная программа
class Program
{
    static void Main(string[] args)
    {
        // Создание объектов
        Product scanner = new Scanner("HP Scanner", 150.99);
        Product tablet = new Tablet("iPad", 499.99);
        Product computer = new Computer("Dell PC", 999.99);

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
    }
}

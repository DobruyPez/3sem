using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.Serialization;
using System.Xml.Linq;
using System.Xml.Serialization;
using System.Xml.XPath;

interface ICloneable
{
    object Clone();
}

[Serializable]
public abstract class BaseClone : ICloneable
{
    public abstract object Clone();
}

[Serializable]
public class Scanner : PrintingDevice
{
    public Scanner() : base(string.Empty, 0.0) { }
    public Scanner(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Scanner: {Name}, Price: {Price}";
    }

    public override object Clone()
    {
        return new Scanner(this.Name, this.Price);
    }
}

[Serializable]
[XmlInclude(typeof(Scanner))]
[XmlInclude(typeof(Tablet))]
[XmlInclude(typeof(Computer))]
public abstract class Product : BaseClone
{
    public string Name { get; set; }
    public double Price { get; set; }

    protected Product(string name, double price)
    {
        Name = name;
        Price = price;
    }

    public override object Clone()
    {
        return this.MemberwiseClone();
    }
}

[Serializable]
public class Technology : Product
{
    public Technology(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Technology: {Name}, Price: {Price}";
    }
}

[Serializable]
public class PrintingDevice : Technology
{
    public PrintingDevice(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Printing Device: {Name}, Price: {Price}";
    }

}

[Serializable]
public sealed class Tablet : Computer
{
    public Tablet() : base(string.Empty, 0.0) { }
    public Tablet(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Tablet: {Name}, Price: {Price}";
    }
}

[Serializable]
public class Computer : Technology
{
    public Computer() : base(string.Empty, 0.0) { }
    public Computer(string name, double price) : base(name, price) { }

    public override string ToString()
    {
        return $"Computer: {Name}, Price: {Price}";
    }
}

// Класс Printer для вывода
public class Printer
{
    public void IAmPrinting(BaseClone obj)
    {
        Console.WriteLine(obj.ToString());
    }
}

// Пример использования
class Program
{
    static void Main(string[] args)
    {
        // Создание объектов
        Product scanner = new Scanner("HP Scanner", 150.99);
        Product tablet = new Tablet("iPad", 499.99);
        Product computer = new Computer("Dell PC", 999.99);

        // Проверка Clone
        BaseClone clonedScanner = (BaseClone)scanner.Clone();
        Console.WriteLine("Cloned Scanner: " + clonedScanner);

        // Работа с объектами через ссылки на абстрактные классы
        Printer printer = new Printer();
        printer.IAmPrinting(scanner);
        printer.IAmPrinting(tablet);
        printer.IAmPrinting(computer);

        // Проверка Clone для других объектов
        BaseClone clonedTablet = (BaseClone)tablet.Clone();
        Console.WriteLine("Cloned Tablet: " + clonedTablet);

        Console.WriteLine("//1");

        // Инициализация сериализаторов
        ISerializer binarySerializer = new BinarySerializer();
        ISerializer jsonSerializer = new JsonSerializer();
        ISerializer xmlSerializer = new XmlSerializerCustom();
        JsonSerializer jsonSerializerForList = new JsonSerializer();

        // Пути для файлов
        string binaryFile = "product_binary.dat";
        string jsonFile = "product.json";
        string xmlFile = "product.xml";

        // Сериализация объектов
        binarySerializer.Serialize(scanner, binaryFile);
        jsonSerializer.Serialize(tablet, jsonFile);
        xmlSerializer.Serialize(computer, xmlFile);

        Console.WriteLine("Serialization completed.");

        // Десериализация объектов
        Scanner deserializedBinaryScanner = binarySerializer.Deserialize<Scanner>(binaryFile);
        Scanner deserializedJsonScanner = jsonSerializer.Deserialize<Scanner>(jsonFile);
        Computer deserializedXmlScanner = xmlSerializer.Deserialize<Computer>(xmlFile);

        Console.WriteLine("Deserialization completed.");

        // Вывод десериализованных объектов
        Console.WriteLine("Deserialized from Binary: " + deserializedBinaryScanner);
        Console.WriteLine("Deserialized from JSON: " + deserializedJsonScanner);
        Console.WriteLine("Deserialized from XML: " + deserializedXmlScanner);

        Console.WriteLine("//2");

        // Создание списка объектов
        List<Tablet> products = new List<Tablet>
        {
            new Tablet("iPad", 499.99),
            new Tablet("iPad1", 500.01),
            new Tablet("iPad2", 600.11)
        };

        // Сериализация коллекции
        jsonSerializerForList.SerializeCollection<Tablet>(products, "products.json");
        Console.WriteLine("Collection serialized.");

        // Десериализация коллекции
        List<Tablet> deserializedProducts = jsonSerializerForList.DeserializeCollection<Tablet>("products.json");
        Console.WriteLine("Collection deserialized.");

        // Вывод десериализованных объектов
        foreach (var product in deserializedProducts)
        {
            Console.WriteLine(product.ToString());
        }

        Console.WriteLine("//3");

        string xmlContent = @"<?xml version='1.0'?>
        <Computer xmlns:xsi='http://www.w3.org/2001/XMLSchema-instance' xmlns:xsd='http://www.w3.org/2001/XMLSchema'>
            <Name>Dell PC</Name>
            <Price>999.99</Price>
        </Computer>";

        // Загружаем XML в XDocument
        XDocument doc = XDocument.Parse(xmlContent);
        XDocument doc1 = XDocument.Load(xmlFile);

        var name = doc.XPathSelectElement("/Computer/Name")?.Value;
        var name1 = doc1.XPathSelectElement("/Computer/Name")?.Value;
        Console.WriteLine("Name from rext: " + name); // Output: Dell PC
        Console.WriteLine("Name from file: " + name1); // Output: Dell PC

        var price = doc.XPathSelectElement("/Computer/Price")?.Value;
        var price1 = doc1.XPathSelectElement("/Computer/Price")?.Value;
        Console.WriteLine("Price from rext: " + price); // Output: 999.99
        Console.WriteLine("Price from file: " + price1); // Output: 999.99

        Console.WriteLine("//3");

        // Создание нового XML документа
        XDocument xmlDoc = new XDocument(
            new XElement("Computers",
                new XElement("Computer",
                    new XElement("Name", "Dell PC"),
                    new XElement("Price", "999.99"),
                    new XElement("Brand", "Dell")
                ),
                new XElement("Computer",
                    new XElement("Name", "HP Laptop"),
                    new XElement("Price", "799.99"),
                    new XElement("Brand", "HP")
                )
            )
        );

        Console.WriteLine(xmlDoc);

        // Запрос 1: Получить все компьютеры с ценой больше 800
        var expensiveComputers = from c in xmlDoc.Descendants("Computer")
                                 where (decimal)c.Element("Price") > 800
                                 select c;

        Console.WriteLine("\nExpensive Computers:");
        foreach (var computerFromTask3 in expensiveComputers)
        {
            Console.WriteLine(computerFromTask3.Element("Name").Value);
        }

        // Запрос 2: Получить имена всех брендов
        var brands = from c in xmlDoc.Descendants("Computer")
                     select c.Element("Brand")?.Value;

        Console.WriteLine("\nBrands:");
        foreach (var brand in brands)
        {
            Console.WriteLine(brand);
        }
    }
}

using System;
using System.Collections;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Xml;
using System.Xml.Linq;
using Newtonsoft.Json;

public interface IOperations<T>
{
    void Add(T item);
    void Remove(T item);
    void View();
}

public class CollectionType<T> : IOperations<T> /*where T : class*/
{
    private List<T> collection = new List<T>();

    public void Add(T item)
    {
        if (item == null)
            throw new ArgumentNullException(nameof(item), "Item cannot be null");
        collection.Add(item);
    }

    public void Remove(T item)
    {
        if (!collection.Remove(item))
            Console.WriteLine("Item not found in the collection.");
    }

    public void View()
    {
        foreach (var item in collection)
            Console.WriteLine(item);
    }

    public T Find(Predicate<T> predicate)
    {
        return collection.Find(predicate);
    }

    public void SaveToFile(string filePath)
    {
        string json = JsonConvert.SerializeObject(collection, Newtonsoft.Json.Formatting.Indented);
        File.WriteAllText(filePath, json);
    }

    public void LoadFromFile(string filePath)
    {
        if (!File.Exists(filePath))
            throw new FileNotFoundException("File not found", filePath);
        string json = File.ReadAllText(filePath);
        collection = JsonConvert.DeserializeObject<List<T>>(json) ?? new List<T>();
    }
}

interface ICloneable
{
    bool DoClone();
}

abstract class BaseClone
{
    public abstract bool DoClone();
}

abstract class Product : BaseClone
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

    // Переопределение ToString()
    public override string ToString()
    {
        return $"Technology: {Name}, Price: {Price}";
    }
}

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

public class CustomItem
{
    public string Name { get; set; }
    public double Value { get; set; }

    public override string ToString()
    {
        return $"CustomItem: Name={Name}, Value={Value}";
    }
}


public class Program
{
    public static void Main()
    {
        try
        {
            CollectionType<int> intCollection = new CollectionType<int>(); // Ошибка: ограничение на class

            // Создание коллекции с типом CustomItem
            CollectionType<CustomItem> customCollection = new CollectionType<CustomItem>();
            CollectionType<Product> customCollection1 = new CollectionType<Product>();

            // Добавление элементов
            customCollection.Add(new CustomItem { Name = "Item1", Value = 10 });
            customCollection.Add(new CustomItem { Name = "Item2", Value = 20 });
            customCollection.Add(new CustomItem { Name = "Item2", Value = 20 });
            //Product printer = new PrintingDevice("Dell PC", 999.99);
            customCollection1.Add(new PrintingDevice("Dell PC", 999.99));
            customCollection1.Add(new PrintingDevice("Dell PC1", 99.99));
            customCollection1.Add(new PrintingDevice("Dell PC2", 9.99));

            // Просмотр коллекции
            Console.WriteLine("Current collection:");
            customCollection.View();
            customCollection1.View();

            // Сохранение в файл
            string filePath = "customCollection.json";
            customCollection.SaveToFile(filePath);
            Console.WriteLine($"Collection saved to {filePath}");

            // Загрузка из файла
            CollectionType<CustomItem> loadedCollection = new CollectionType<CustomItem>();
            loadedCollection.LoadFromFile(filePath);
            Console.WriteLine("\nLoaded collection:");
            loadedCollection.View();
        }
        catch (Exception e)
        {
            Console.WriteLine(e.Message);
        }

    }
}

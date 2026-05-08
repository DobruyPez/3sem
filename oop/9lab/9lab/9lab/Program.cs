using _9lab;
using System;
using System.Collections.Generic;
using System.Linq;

public class Computer : IEquatable<Computer>
{
    public string Brand { get; set; }
    public string Model { get; set; }
    public double ProcessorSpeed { get; set; }
    public int RAM { get; set; }
    public int Storage { get; set; }

    public Computer(string brand, string model, double processorSpeed, int ram, int storage)
    {
        Brand = brand;
        Model = model;
        ProcessorSpeed = processorSpeed;
        RAM = ram;
        Storage = storage;
    }

    public override string ToString()
    {
        return $"{Brand} {Model}: {ProcessorSpeed} GHz, {RAM} GB RAM, {Storage} GB Storage";
    }

    // Реализация сравнения для ISet<T> (например, уникальные элементы)
    public bool Equals(Computer other)
    {
        if (other == null) return false;

        return Brand == other.Brand
            && Model == other.Model
            && ProcessorSpeed == other.ProcessorSpeed
            && RAM == other.RAM
            && Storage == other.Storage;
    }

    public override bool Equals(object obj) => Equals(obj as Computer);

    public override int GetHashCode()
    {
        return HashCode.Combine(Brand, Model, ProcessorSpeed, RAM, Storage);
    }
}

public class ComputerCollection : ISet<Computer>
{
    private readonly HashSet<Computer> _computers = new();

    public void Add(Computer computer)
    {
        if (_computers.Add(computer))
        {
            Console.WriteLine($"Добавлен: {computer}");
        }
        else
        {
            Console.WriteLine($"Компьютер уже существует в коллекции: {computer}");
        }
    }

    public bool IsProperSubsetOf(IEnumerable<Computer> other)
    {
        return _computers.IsProperSubsetOf(other);
    }

    public bool IsProperSupersetOf(IEnumerable<Computer> other)
    {
        return _computers.IsProperSupersetOf(other);
    }

    public void SymmetricExceptWith(IEnumerable<Computer> other)
    {
        _computers.SymmetricExceptWith(other);
    }

    public bool Remove(Computer computer)
    {
        if (_computers.Remove(computer))
        {
            Console.WriteLine($"Удален: {computer}");
            return true;
        }
        Console.WriteLine($"Компьютер не найден: {computer}");
        return false;
    }

    public bool Contains(Computer computer)
    {
        return _computers.Contains(computer);
    }

    public void Clear()
    {
        _computers.Clear();
        Console.WriteLine("Коллекция очищена.");
    }

    public IEnumerable<Computer> FindByBrand(string brand)
    {
        return _computers.Where(c => c.Brand.Equals(brand, StringComparison.OrdinalIgnoreCase));
    }

    public void DisplayAll()
    {
        if (_computers.Count == 0)
        {
            Console.WriteLine("Коллекция пуста.");
            return;
        }

        Console.WriteLine("Список компьютеров:");
        foreach (var computer in _computers)
        {
            Console.WriteLine(computer);
        }
    }

    public int Count => _computers.Count;

    public bool IsReadOnly => false;

    public void CopyTo(Computer[] array, int arrayIndex)
    {
        _computers.CopyTo(array, arrayIndex);
    }

    public IEnumerator<Computer> GetEnumerator()
    {
        return _computers.GetEnumerator();
    }

    System.Collections.IEnumerator System.Collections.IEnumerable.GetEnumerator()
    {
        return GetEnumerator();
    }

    public void UnionWith(IEnumerable<Computer> other)
    {
        _computers.UnionWith(other);
    }

    public void IntersectWith(IEnumerable<Computer> other)
    {
        _computers.IntersectWith(other);
    }

    public void ExceptWith(IEnumerable<Computer> other)
    {
        _computers.ExceptWith(other);
    }

    public bool IsSubsetOf(IEnumerable<Computer> other)
    {
        return _computers.IsSubsetOf(other);
    }

    public bool IsSupersetOf(IEnumerable<Computer> other)
    {
        return _computers.IsSupersetOf(other);
    }

    public bool Overlaps(IEnumerable<Computer> other)
    {
        return _computers.Overlaps(other);
    }

    public bool SetEquals(IEnumerable<Computer> other)
    {
        return _computers.SetEquals(other);
    }

    bool ISet<Computer>.Add(Computer item)
    {
        throw new NotImplementedException();
    }
}

class Program
{
    static void Main()
    {
        Console.WriteLine("---------------------------------------------------------------------------");
        Console.WriteLine("//1");
        var computerCollection = new ComputerCollection();

        // Добавляем компьютеры
        var computer1 = new Computer("Dell", "XPS 13", 3.1, 16, 512);
        var computer2 = new Computer("Apple", "MacBook Air", 3.2, 8, 256);
        var computer3 = new Computer("HP", "Pavilion", 2.9, 8, 1024);


        computerCollection.Add(computer1);
        computerCollection.Add(computer2);
        computerCollection.Add(computer3);

        computerCollection.DisplayAll();

        // Поиск по бренду
        var dellComputers = computerCollection.FindByBrand("Dell");
        Console.WriteLine("\nПоиск по бренду 'Dell':");
        foreach (var dell in dellComputers)
        {
            Console.WriteLine(dell);
        }

        // Удаление компьютера
        computerCollection.Remove(computer1);
        computerCollection.DisplayAll();

        // Очистка коллекции
        computerCollection.Clear();

        // Вывод коллекции после удаления
        Console.WriteLine("\nСписок после удаления:");
        computerCollection.DisplayAll();


        Console.WriteLine("---------------------------------------------------------------------------");
        Console.WriteLine("//2");
        // Создаем объект класса UniversCollection
        var collection = new UniversCollection<Computer>();

        // a. Заполняем HashSet
        Computer[] computers = new Computer[3] { computer1, computer2, computer3 };
        collection.FillHashSet(computers);
        collection.PrintHashSet();

        // b. Удаляем элементы из HashSet
        collection.RemoveFromHashSet(new[] { computer1 });
        Console.WriteLine("\nПосле удаления элементов:");
        collection.PrintHashSet();

        // c. Добавляем новые элементы
        collection.AddToHashSet(computers);
        Console.WriteLine("\nПосле добавления новых элементов:");
        collection.PrintHashSet();

        // d. Заполняем Dictionary из HashSet
        collection.FillDictionaryFromHashSet();
        collection.PrintDictionary();

        // f. Поиск значения в Dictionary
        bool found = collection.FindInDictionary(computer1);
        Console.WriteLine($"\nПоиск значения {computer1}: {(found ? "Найдено" : "Не найдено")}");


        Console.WriteLine("---------------------------------------------------------------------------");
        Console.WriteLine("//3");

        ObservadleColl collection1 = new ObservadleColl();

        // Добавляем элементы
        collection1.AddComputer(new Computer1("Inspiron 15", "Dell", 2020));
        collection1.AddComputer(new Computer1("MacBook Pro", "Apple", 2021));

        // Выводим текущую коллекцию
        collection1.DisplayAllComputers1();

        // Удаляем элемент
        collection1.RemoveComputerAt(0);

        // Добавляем еще один элемент
        collection1.AddComputer(new Computer1("ThinkPad X1", "Lenovo", 2019));

        // Выводим текущую коллекцию
        collection1.DisplayAllComputers1();
    }
}

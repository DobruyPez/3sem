using System;
using System.Collections;
using System.Collections.Generic;
using System.Linq;

public class MyList<T> : IEnumerable<T>
{
    private List<T> list = new List<T>();

    // Перегрузка оператора +
    public static MyList<T> operator +(T item, MyList<T> myList)
    {
        myList.list.Insert(0, item);
        return myList;
    }

    // Перегрузка оператора --
    public static MyList<T> operator --(MyList<T> myList)
    {
        if (myList.list.Count > 0)
            myList.list.RemoveAt(0);
        return myList;
    }

    // Перегрузка оператора !=
    public static bool operator !=(MyList<T> list1, MyList<T> list2)
    {
        return !Equals(list1, list2);
    }

    // Перегрузка оператора ==
    public static bool operator ==(MyList<T> list1, MyList<T> list2)
    {
        return Equals(list1, list2);
    }

    // Переопределение методов Equals и GetHashCode
    public override bool Equals(object? obj)
    {
        if (obj is MyList<T> otherList)
        {
            return list.SequenceEqual(otherList.list);
        }
        return false;
    }

    public override int GetHashCode()
    {
        return list.GetHashCode();
    }

    // Перегрузка оператора *
    public static MyList<T> operator *(MyList<T> list1, MyList<T> list2)
    {
        MyList<T> newList = new MyList<T>();
        newList.list.AddRange(list1.list);
        newList.list.AddRange(list2.list);
        return newList;
    }

    // Метод для добавления элементов
    public void Add(T item)
    {
        list.Add(item);
    }

    // Метод для отображения списка
    public void Display()
    {
        foreach (var item in list)
        {
            Console.WriteLine(item);
        }
    }

    // Метод для подсчета количества элементов
    public int Count()
    {
        return list.Count;
    }

    public IEnumerator<T> GetEnumerator()
    {
        return list.GetEnumerator();
    }

    IEnumerator IEnumerable.GetEnumerator()
    {
        return GetEnumerator();
    }

    public Production Prod { get; set; } = new Production();

    public class Production
    {
        public int Id { get; set; }
        public string OrganizationName { get; set; } = string.Empty;
    }

    public static class StaticNestedClass
    {
        public static void ShowMessage()
        {
            Console.WriteLine("Привет из статического вложенного класса");
        }
    }

    public Developer Dev { get; set; } = new Developer();

    public class Developer
    {
        public string FullName { get; set; } = string.Empty;
        public int Id { get; set; }
        public string Department { get; set; } = string.Empty;
    }
}

// Статический класс 
public static class StatisticOperation
{
    // Сумма элементов
    public static int Sum(MyList<int> list)
    {
        int sum = 0;
        foreach (var item in list)
        {
            sum += item;
        }
        return sum;
    }

    // Разница между максимальным и минимальным
    public static int Difference(MyList<int> list)
    {
        if (list.Count() == 0) return 0;
        int max = list.Max();
        int min = list.Min();
        return max - min;
    }

    // Подсчет количества элементов
    public static int Count(MyList<int> list)
    {
        return list.Count();
    }
}

public static class ExtensionMethods
{
    // Подсчет количества слов с заглавной буквы
    public static void HelloWorld()
    {
        Console.WriteLine("\nHello world!!!");
    }
    // Подсчет количества слов с заглавной буквы
    public static int CountCapitalizedWords(this string str)
    {
        string[] words = str.Split(' ');
        int count = 0;
        foreach (var word in words)
        {
            if (!string.IsNullOrEmpty(word) && char.IsUpper(word[0]))
            {
                count++;
            }
        }
        return count;
    }

    // Подсчет количества слов с заглавной буквы
    public static void PrintCountCapitalizedWords(this string str)
    {
        string[] words = str.Split(' ');
        int count = 0;
        foreach (var word in words)
        {
            if (!string.IsNullOrEmpty(word) && char.IsUpper(word[0]))
            {
                count++;
            }
        }
;        Console.WriteLine($"\nКоличество элементов статический метод: {count}");
    }

    // Проверка на повторяющиеся элементы в списке
    public static bool HasDuplicates<T>(this MyList<T> list)
    {
        HashSet<T> set = new HashSet<T>();
        foreach (var item in list)
        {
            if (!set.Add(item))
            {
                return true;
            }
        }
        return false;
    }
}

public class Program
{
    public static void Main(string[] args)
    {
        MyList<int> list1 = new MyList<int>();
        MyList<int> list2 = new MyList<int>();

        //list2.StaticNestedClass.ShowMessage();

        list1.Add(1);
        list1.Add(2);
        list2.Add(3);
        list2.Add(4);

        list1 = 5 + list1;
        --list1;
        MyList<int> mergedList = list1 * list2;

        list1.Prod.Id = 1;
        list1.Prod.OrganizationName = "BSTU Corp";

        list1.Dev.FullName = "Stas Drozd";
        list1.Dev.Id = 123;
        list1.Dev.Department = "IT";

        Console.WriteLine("Список list1:");
        list1.Display();

        int sum = StatisticOperation.Sum(list1);
        int difference = StatisticOperation.Difference(list1);
        int count = StatisticOperation.Count(list1);

        Console.WriteLine($"\nСумма элементов: {sum}");
        Console.WriteLine($"Разница между максимальным и минимальным: {difference}");
        Console.WriteLine($"Количество элементов: {count}");

        string text = "Stas Drozd is The Student";
        int capitalWords = text.CountCapitalizedWords();
        text.PrintCountCapitalizedWords();
        bool hasDuplicates = list1.HasDuplicates();
        //bool hasDuplicates1 = list1.HelloWorld();

        Console.WriteLine($"Количество слов с заглавной буквы: {capitalWords}");
        Console.WriteLine($"Есть ли дубликаты в списке: {hasDuplicates}");

        ExtensionMethods.HelloWorld();
    }
}

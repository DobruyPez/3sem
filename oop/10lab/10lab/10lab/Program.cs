using System;
using System.Collections.Generic;
using System.Linq;

public class Book
{
    public string Title { get; set; }
    public string Author { get; set; }
    public int Year { get; set; }
    public double Price { get; set; }
    public int Pages { get; set; }
}

public class Author
{
    public string Name { get; set; }
    public string Country { get; set; }
}

public class Program
{
    public static void Main()
    {
        // Массив месяцев
        string[] months = new string[]
        {
            "June", "July", "May", "December", "January", "February", "March",
            "April", "October", "November", "August", "September"
        };

        // 1. Запросы с использованием LINQ для массива месяцев
        int n = 4; // Пример длины
        var monthsWithLengthN = months.Where(month => month.Length == n);
        Console.WriteLine("Месяцы с длиной имени равной " + n + ": " + string.Join(", ", monthsWithLengthN));

        var summerWinterMonths = months.Where(month =>
            month == "June" || month == "July" || month == "August" ||
            month == "December" || month == "January" || month == "February");
        Console.WriteLine("Летние и зимние месяцы: " + string.Join(", ", summerWinterMonths));

        var sortedMonths = months.OrderBy(month => month);
        Console.WriteLine("Месяцы в алфавитном порядке: " + string.Join(", ", sortedMonths));

        var monthsWithUAndLength = months.Where(month => month.Contains('u') && month.Length >= 4);
        Console.WriteLine("Месяцы, содержащие букву 'u' и длиной имени не менее 4: " + string.Join(", ", monthsWithUAndLength));



        // 2. Создание коллекции List<Book>
        List<Book> books = new List<Book>
        {
            new Book { Title = "Book 1", Author = "Author 1", Year = 2000, Price = 15.99, Pages = 200 },
            new Book { Title = "Book 2", Author = "Author 2", Year = 2010, Price = 25.99, Pages = 250 },
            new Book { Title = "Book 3", Author = "Author 1", Year = 2005, Price = 18.99, Pages = 150 },
            new Book { Title = "Book 4", Author = "Author 3", Year = 2015, Price = 12.99, Pages = 180 },
            new Book { Title = "Book 5", Author = "Author 2", Year = 2020, Price = 19.99, Pages = 220 },
            new Book { Title = "Book 6", Author = "Author 1", Year = 2012, Price = 22.99, Pages = 200 },
            new Book { Title = "Book 7", Author = "Author 4", Year = 2018, Price = 30.99, Pages = 300 },
            new Book { Title = "Book 8", Author = "Author 2", Year = 2013, Price = 17.99, Pages = 250 },
            new Book { Title = "Book 9", Author = "Author 3", Year = 2010, Price = 21.99, Pages = 170 },
            new Book { Title = "Book 10", Author = "Author 5", Year = 2019, Price = 24.99, Pages = 190 }
        };

        // 3. Запросы с использованием LINQ для коллекции книг
        var booksByAuthorAndYear = books.Where(b => b.Author == "Author 1" && b.Year == 2005).ToList();
        Console.WriteLine("тестовое!!!");

        var booksByAuthorAndYear1 = books.Where(b => b.Price > 15 && b.Price < 18).ToList();
        foreach(var book in booksByAuthorAndYear1)
        {
            Console.WriteLine("name" + book.Title + "author" +book.Author);

        }
        Console.WriteLine("\nКниги автора 'Author 1' и года 2005:");
        foreach (var book in booksByAuthorAndYear)
            Console.WriteLine(book.Title);

        int year = 2005;
        var booksAfterYear = books.Where(b => b.Year > year).ToList();
        Console.WriteLine("\nКниги, выпущенные после 2005 года:");
        foreach (var book in booksAfterYear)
            Console.WriteLine(book.Title);

        var thinnestBook = books.OrderBy(b => b.Pages).First();
        Console.WriteLine("\nСамая тонкая книга: " + thinnestBook.Title);

        var top5ThickBooksCheap = books.OrderByDescending(b => b.Pages).ThenBy(b => b.Price).Take(5).ToList();
        Console.WriteLine("\nПять самых толстых книг по низкой цене:");
        foreach (var book in top5ThickBooksCheap)
            Console.WriteLine(book.Title);

        var booksSortedByPrice = books.OrderBy(b => b.Price).ToList();
        Console.WriteLine("\nКниги, отсортированные по цене:");
        foreach (var book in booksSortedByPrice)
            Console.WriteLine(book.Title);

        // 4. Пример сложного запроса с использованием разных операторов
        var complexQuery = books
        .Where(b => b.Year > 2000)                    // Условие
        .OrderBy(b => b.Price)                         // Упорядочивание
        .GroupBy(b => b.Author)                        // Группировка
        .Select(g => new { Author = g.Key, Books = g.ToList() }) // Результат по группам
        .ToList();
        Console.WriteLine("\nКомплексный запрос:");
        foreach (var group in complexQuery)
        {
            Console.WriteLine($"Автор: {group.Author}");
            foreach (var book in group.Books)
            {
                Console.WriteLine($"  - {book.Title}, {book.Price}$");
            }
        }

        // 5. Пример запроса с использованием Join
        List<Author> authors = new List<Author>
        {
            new Author { Name = "Author 1", Country = "USA" },
            new Author { Name = "Author 2", Country = "UK" },
            new Author { Name = "Author 3", Country = "USA" },
            new Author { Name = "Author 4", Country = "Canada" },
            new Author { Name = "Author 5", Country = "USA" }
        };

        var booksWithAuthors = from book in books
                               join author in authors on book.Author equals author.Name
                               where author.Country == "USA" && book.Year == 2005
                               select new { book.Title, book.Year, author.Name };
        Console.WriteLine("\nКниги авторов из США, выпущенные в 2005 году:");
        foreach (var item in booksWithAuthors)
            Console.WriteLine($"{item.Name} - {item.Title}, {item.Year}");

        var booksAfterYearJoin = from book in books
                                 join author in authors on book.Author equals author.Name
                                 where book.Year > 2005
                                 select new { book.Title, book.Year, author.Name };
        Console.WriteLine("\nКниги, выпущенные после 2005 года:");
        foreach (var item in booksAfterYearJoin)
            Console.WriteLine($"{item.Name} - {item.Title}, {item.Year}");
    }
}

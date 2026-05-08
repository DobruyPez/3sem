using System;

public class Game
{
    public event Action<int>? Attack; 
    public event Action<int>? Heal;  

    public void OnAttack(int damage) => Attack?.Invoke(damage);
    public void OnHeal(int healing) => Heal?.Invoke(healing);
}

public class GameObject
{
    public string Name { get; private set; }
    public int Health { get; private set; }

    public GameObject(string name, int initialHealth)
    {
        Name = name;
        Health = initialHealth;
    }

    public void ReactToAttack(int damage)
    {
        Health -= damage;
        if (Health < 0) Health = 0;
        Console.WriteLine($"{Name} получил урон {damage}. Текущее здоровье: {Health}");
    }

    public void ReactToHeal(int healing)
    {
        Health += healing;
        Console.WriteLine($"{Name} восстановил {healing} здоровья. Текущее здоровье: {Health}");
    }
}

class Program
{
    static void Main()
    {
        Game game = new Game();

        GameObject player1 = new GameObject("Игрок 1", 100);
        GameObject player2 = new GameObject("Игрок 52", 120);
        GameObject enemy = new GameObject("Враг", 150);

        game.Attack += player1.ReactToAttack;
        game.Attack += player2.ReactToAttack;
        game.Attack += enemy.ReactToAttack;

        game.Heal += player1.ReactToHeal;
        game.Heal += player2.ReactToHeal;

        Console.WriteLine("Атака на 30 урона:");
        game.OnAttack(30);

        Console.WriteLine("\nЛечение на 20:");
        game.OnHeal(20);

        Console.WriteLine("\nЕще одна атака на 50 урона:");
        game.OnAttack(50);

        Console.WriteLine("\nСостояние объектов после событий:");
        Console.WriteLine($"{player1.Name}: {player1.Health} здоровья");
        Console.WriteLine($"{player2.Name}: {player2.Health} здоровья");
        Console.WriteLine($"{enemy.Name}: {enemy.Health} здоровья");
    }
}

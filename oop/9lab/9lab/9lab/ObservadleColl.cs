using System.Collections.ObjectModel;
using System.Collections.Specialized;

namespace _9lab
{
    class Computer1
    {
        public string Model { get; set; }
        public string Fabricator { get; set; }
        public int YearProduction { get; set; }

        public Computer1(string модель, string производитель, int годВыпуска)
        {
            Model = модель;
            Fabricator = производитель;
            YearProduction = годВыпуска;
        }

        public override string ToString()
        {
            return $"Модель: {Model}, Производитель: {Fabricator}, Год выпуска: {YearProduction}";
        }
    }

    internal class ObservadleColl
    {
        private ObservableCollection<Computer1> _computers;

        public ObservadleColl()
        {
            _computers = new ObservableCollection<Computer1>();
            _computers.CollectionChanged += OnCollectionChanged;
        }

        public void AddComputer(Computer1 computer)
        {
            _computers.Add(computer);
        }

        public void RemoveComputerAt(int index)
        {
            if (index >= 0 && index < _computers.Count)
            {
                _computers.RemoveAt(index);
            }
            else
            {
                Console.WriteLine("Индекс вне допустимого диапазона.");
            }
        }

        public void DisplayAllComputers1()
        {
            Console.WriteLine("\nТекущая коллекция компьютеров:");
            foreach (var computer in _computers)
            {
                Console.WriteLine(computer);
            }
        }

        private void OnCollectionChanged(object sender, NotifyCollectionChangedEventArgs e)
        {
            Console.WriteLine("\nКоллекция изменена:");
            switch (e.Action)
            {
                case NotifyCollectionChangedAction.Add:
                    Console.WriteLine("Добавлены элементы:");
                    foreach (var item in e.NewItems)
                    {
                        Console.WriteLine(item);
                    }
                    break;

                case NotifyCollectionChangedAction.Remove:
                    Console.WriteLine("Удалены элементы:");
                    foreach (var item in e.OldItems)
                    {
                        Console.WriteLine(item);
                    }
                    break;

                case NotifyCollectionChangedAction.Replace:
                    Console.WriteLine("Заменены элементы:");
                    Console.WriteLine("Старые:");
                    foreach (var item in e.OldItems)
                    {
                        Console.WriteLine(item);
                    }
                    Console.WriteLine("Новые:");
                    foreach (var item in e.NewItems)
                    {
                        Console.WriteLine(item);
                    }
                    break;

                case NotifyCollectionChangedAction.Move:
                    Console.WriteLine("Элементы перемещены.");
                    break;

                case NotifyCollectionChangedAction.Reset:
                    Console.WriteLine("Коллекция сброшена.");
                    break;
            }
        }
    }
}

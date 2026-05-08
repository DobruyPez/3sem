using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _15lab
{
    // 7 Задание
    internal class StoreSimulation
    {
        // 7 Задание
        public static async Task Store()
        {
            int arraySize = 5;  // Количество товаров для поставки (по одному для каждого поставщика)
            int maxPurchases = 10; // Количество попыток покупки для каждого покупателя

            // Инициализация BlockingCollection для хранения товаров
            var store = new BlockingCollection<string>(new ConcurrentBag<string>());

            // Инициализация списка товаров
            var products = new[] { "Washing Machine", "Refrigerator", "Microwave", "Vacuum Cleaner", "Dishwasher" };

            // Инициализация CancellationTokenSource для контроля отмены задач
            var cancellationTokenSource = new CancellationTokenSource();
            var cancellationToken = cancellationTokenSource.Token;

            // Запуск поставщиков
            var suppliers = new[]
            {
                Task.Run(() => Supplier(store, products[0], 1000, cancellationToken)),
                Task.Run(() => Supplier(store, products[1], 2000, cancellationToken)),
                Task.Run(() => Supplier(store, products[2], 1500, cancellationToken)),
                Task.Run(() => Supplier(store, products[3], 1200, cancellationToken)),
                Task.Run(() => Supplier(store, products[4], 1800, cancellationToken))
            };

            // Запуск покупателей
            var buyers = Enumerable.Range(1, 10).Select(i =>
                Task.Run(() => Buyer(store, i, maxPurchases, cancellationToken))
            ).ToArray();

            // Даем время на выполнение
            await Task.WhenAll(suppliers.Concat(buyers));

            // Завершаем работу поставщиков, когда все покупатели закончат покупки
            cancellationTokenSource.Cancel();
        }

        // Метод для симуляции работы поставщика
        static async Task Supplier(BlockingCollection<string> store, string product, int speed, CancellationToken cancellationToken)
        {
            int productCount = 0;

            while (!cancellationToken.IsCancellationRequested && productCount < 10) // Ограничим количество добавленных товаров
            {
                // Поставщик добавляет товар на склад
                store.Add(product);
                Console.WriteLine($"Supplier added: {product}");

                // Печать текущего состояния склада
                Console.WriteLine("Current store contents: " + string.Join(", ", store));

                // Пауза перед добавлением следующего товара
                await Task.Delay(speed);

                productCount++;
            }
        }

        // Метод для симуляции работы покупателя
        static async Task Buyer(BlockingCollection<string> store, int buyerId, int maxPurchases, CancellationToken cancellationToken)
        {
            int purchaseCount = 0;

            while (!cancellationToken.IsCancellationRequested && purchaseCount < maxPurchases)
            {
                // Покупатель пытается купить товар, если он есть
                if (store.TryTake(out string purchasedItem))
                {
                    Console.WriteLine($"Buyer {buyerId} purchased: {purchasedItem}");
                    purchaseCount++;
                }
                else
                {
                    Console.WriteLine($"Buyer {buyerId} found no items and left.");
                    break; 
                }

                await Task.Delay(500);
            }
        }
    }
}

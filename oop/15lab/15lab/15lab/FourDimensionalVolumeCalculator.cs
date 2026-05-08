using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System;
using System.Threading.Tasks;

namespace _15lab
{
    class FourDimensionalVolumeCalculator
    {
        public static double Task1()
        {
            Console.WriteLine($"Task1 (ID: {Task.CurrentId}) is running...");
            return 3.0; 
        }

        public static double Task2()
        {
            Console.WriteLine($"Task2 (ID: {Task.CurrentId}) is running...");
            return 4.0; 
        }

        public static double Task3()
        {
            Console.WriteLine($"Task3 (ID: {Task.CurrentId}) is running...");
            return 5.0; 
        }

        public static double CalculateVolume(double a, double b, double c, double d)
        {
            Console.WriteLine($"Calculating volume with a={a}, b={b}, c={c}, d={d}...");
            return (a * b * c) * d;
        }

        // 3 Задание
        public static async Task<double> CalculateVolumeAsync()
        {
            Task<double> task1 = Task.Run(() => Task1());
            Task<double> task2 = Task.Run(() => Task2());
            Task<double> task3 = Task.Run(() => Task3());

            double d = 2.0; 
            var results = await Task.WhenAll(task1, task2, task3); 

            double a = results[0];
            double b = results[1];
            double c = results[2];

            return CalculateVolume(a, b, c, d);
        }
        
        // 4 Задание

        // Вариант 1: ContinueWith
        public static Task<double> CalculateVolumeWithContinueWith()
        {
            // Запуск первых трех задач
            Task<double> task1 = Task.Run(() => Task1());
            Task<double> task2 = Task.Run(() => Task2());
            Task<double> task3 = Task.Run(() => Task3());

            // Создание продолжительной задачи, которая будет выполняться после завершения всех трех задач
            return Task.WhenAll(task1, task2, task3)
                .ContinueWith(t =>
                {
                    double a = task1.Result;
                    double b = task2.Result;
                    double c = task3.Result;
                    double d = 2.0; 
                    return CalculateVolume(a, b, c, d);
                });
        }

        // Вариант 2: Ожидание с использованием GetAwaiter() и GetResult()
        public static async Task<double> CalculateVolumeWithAwaiter()
        {
            Task<double> task1 = Task.Run(() => Task1());
            Task<double> task2 = Task.Run(() => Task2());
            Task<double> task3 = Task.Run(() => Task3());

            var task1Awaiter = task1.GetAwaiter();
            var task2Awaiter = task2.GetAwaiter();
            var task3Awaiter = task3.GetAwaiter();

            double a = task1Awaiter.GetResult();
            double b = task2Awaiter.GetResult();
            double c = task3Awaiter.GetResult();
            double d = 2.0; 

            return CalculateVolume(a, b, c, d);
        }
    }
}

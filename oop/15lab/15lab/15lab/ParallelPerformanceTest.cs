using System;
using System.Diagnostics;
using System.Linq;
using System.Threading.Tasks;

namespace _15lab
{
    internal class ParallelPerformanceTest
    {
        // 5 Задание
        static public void ParallelPerfomanse()
        {
            int arraySize = 1000000;

            // Инициализация массивов для результатов
            int[] array1 = new int[arraySize];
            int[] array2 = new int[arraySize];
            int[] array3 = new int[arraySize];

            // Обычный цикл for
            Stopwatch stopwatch = new Stopwatch();
            stopwatch.Start();
            for (int i = 0; i < arraySize; i++)
            {
                array1[i] = i;
            }
            stopwatch.Stop();
            Console.WriteLine($"Normal for loop time: {stopwatch.ElapsedMilliseconds} ms");

            // Обычный цикл foreach
            stopwatch.Reset();
            stopwatch.Start();
            foreach (int i in Enumerable.Range(0, arraySize))
            {
                array2[i] = i;
            }
            stopwatch.Stop();
            Console.WriteLine($"Normal foreach loop time: {stopwatch.ElapsedMilliseconds} ms");

            // Параллельный цикл For
            stopwatch.Reset();
            stopwatch.Start();
            Parallel.For(0, arraySize, i =>
            {
                array3[i] = i;
            });
            stopwatch.Stop();
            Console.WriteLine($"Parallel.For loop time: {stopwatch.ElapsedMilliseconds} ms");

            // Параллельный цикл ForEach
            stopwatch.Reset();
            stopwatch.Start();
            Parallel.ForEach(Enumerable.Range(0, arraySize), i =>
            {
                array2[i] = i;
            });
            stopwatch.Stop();
            Console.WriteLine($"Parallel.ForEach loop time: {stopwatch.ElapsedMilliseconds} ms");
        }

        // 6 Задание
        static public void ParallelPerfomanseWithInvoke()
        {
            int arraySize = 1000000;

            // Инициализация массивов для результатов
            int[] array1 = new int[arraySize];
            int[] array2 = new int[arraySize];
            int[] array3 = new int[arraySize];

            // Оценка производительности с использованием Parallel.Invoke()
            Stopwatch stopwatch = new Stopwatch();

            // Запускаем выполнение всех блоков кода параллельно с использованием Parallel.Invoke
            stopwatch.Start();
            Parallel.Invoke(
                () =>
                {
                    // Обычный цикл for
                    for (int i = 0; i < arraySize; i++)
                    {
                        array1[i] = i;
                    }
                },
                () =>
                {
                    // Обычный цикл foreach
                    foreach (int i in Enumerable.Range(0, arraySize))
                    {
                        array2[i] = i;
                    }
                },
                () =>
                {
                    // Параллельный цикл For
                    Parallel.For(0, arraySize, i =>
                    {
                        array3[i] = i;
                    });
                },
                () =>
                {
                    // Параллельный цикл ForEach
                    Parallel.ForEach(Enumerable.Range(0, arraySize), i =>
                    {
                        array2[i] = i;
                    });
                }
            );
            stopwatch.Stop();
            Console.WriteLine($"Parallel.Invoke time: {stopwatch.ElapsedMilliseconds} ms");
        }
    }    
}

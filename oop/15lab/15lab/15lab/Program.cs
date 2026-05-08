using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using static System.Formats.Asn1.AsnWriter;

namespace _15lab
{
    internal class Program
    {
        static async Task Main(string[] args)
        {
            
            Console.WriteLine("//1,2");

            int width = 1920;
            int height = 1080;
            int maxIterations = 1000;
            string outputFile = "mandelbrot.png";
            double minX = -2.5;
            double maxX = 1;
            double minY = -1;
            double maxY = 1;

            Console.WriteLine("Generating Mandelbrot set without cancellation...");
            MandelbrotSet.GenerateMandelbrot(width, height, maxIterations, outputFile, minX, maxX, minY, maxY);

            Console.WriteLine("\nGenerating Mandelbrot set with cancellation token...");
            CancellationTokenSource cts = new CancellationTokenSource();

            Task.Run(() =>
            {
                Thread.Sleep(100); // Cancel after 100ms
                cts.Cancel();
            });

            MandelbrotSet.GenerateMandelbrotWithCancellation(width, height, maxIterations, "mandelbrot_cancellation.png", minX, maxX, minY, maxY, cts.Token);
        
            Console.WriteLine("//3");

            double volume = await FourDimensionalVolumeCalculator.CalculateVolumeAsync();
            Console.WriteLine($"Volume of the four-dimensional shape: {volume}");

            Console.WriteLine("//4");
            
            // Вариант 1: Использование ContinueWith для создания продолжительной задачи
            double volumeWithContinueWith = await FourDimensionalVolumeCalculator.CalculateVolumeWithContinueWith();
            Console.WriteLine($"Volume of the four-dimensional shape (using ContinueWith): {volumeWithContinueWith}");

            // Вариант 2: Использование GetAwaiter() и GetResult() для создания продолжительной задачи
            double volumeWithAwaiter = await FourDimensionalVolumeCalculator.CalculateVolumeWithAwaiter();
            Console.WriteLine($"Volume of the four-dimensional shape (using GetAwaiter and GetResult): {volumeWithAwaiter}");

            Console.WriteLine("//5,6");

            Console.WriteLine("ParallelPerfomanse");
            ParallelPerformanceTest.ParallelPerfomanse();
            Console.WriteLine("ParallelPerfomanseWithInvoke");
            ParallelPerformanceTest.ParallelPerfomanseWithInvoke();

            Console.WriteLine("//7");
            
            await StoreSimulation.Store();

        }
    }
}

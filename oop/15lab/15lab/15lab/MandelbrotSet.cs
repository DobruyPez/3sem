using System;
using System.Drawing;
using System.Diagnostics;
using System.Threading;
using System.Threading.Tasks;

class MandelbrotSet
{
    public static void GenerateMandelbrot(int width, int height, int maxIterations, string outputFile, double minX, double maxX, double minY, double maxY)
    {
        Bitmap bitmap = new Bitmap(width, height);
        Stopwatch stopwatch = new Stopwatch();
        stopwatch.Start();

        Task mandelbrotTask = Task.Run(() =>
        {
            Console.WriteLine($"Task ID: {Task.CurrentId}");

            Parallel.For(0, height, y =>
            {
                for (int x = 0; x < width; x++)
                {
                    double a = minX + (x / (double)width) * (maxX - minX);
                    double b = minY + (y / (double)height) * (maxY - minY);

                    int iterations = ComputeMandelbrot(a, b, maxIterations);

                    Color color = iterations == maxIterations
                        ? Color.Black
                        : Color.FromArgb(255, iterations % 256, (iterations * 5) % 256, (iterations * 10) % 256);

                    lock (bitmap)
                    {
                        bitmap.SetPixel(x, y, color);
                    }
                }
            });
        });

        mandelbrotTask.Wait();
        Console.WriteLine($"Task Completed: {mandelbrotTask.IsCompleted}");
        Console.WriteLine($"Task Status: {mandelbrotTask.Status}");

        stopwatch.Stop();
        Console.WriteLine($"Execution Time: {stopwatch.ElapsedMilliseconds} ms");

        bitmap.Save(outputFile);
        Console.WriteLine($"Mandelbrot set saved to {outputFile}");
    }

    public static void GenerateMandelbrotWithCancellation(int width, int height, int maxIterations, string outputFile, double minX, double maxX, double minY, double maxY, CancellationToken token)
    {
        Bitmap bitmap = new Bitmap(width, height);
        Stopwatch stopwatch = new Stopwatch();
        stopwatch.Start();

        Task mandelbrotTask = Task.Run(() =>
        {
            Console.WriteLine($"Task ID: {Task.CurrentId}");

            try
            {
                Parallel.For(0, height, (y, state) =>
                {
                    for (int x = 0; x < width; x++)
                    {
                        if (token.IsCancellationRequested)
                        {
                            state.Stop();
                            return;
                        }

                        double a = minX + (x / (double)width) * (maxX - minX);
                        double b = minY + (y / (double)height) * (maxY - minY);

                        int iterations = ComputeMandelbrot(a, b, maxIterations);

                        Color color = iterations == maxIterations
                            ? Color.Black
                            : Color.FromArgb(255, iterations % 256, (iterations * 5) % 256, (iterations * 10) % 256);

                        lock (bitmap)
                        {
                            bitmap.SetPixel(x, y, color);
                        }
                    }
                });
            }
            catch (OperationCanceledException)
            {
                Console.WriteLine("Task was cancelled.");
            }
        }, token);

        try
        {
            mandelbrotTask.Wait();
            Console.WriteLine($"Task Completed: {mandelbrotTask.IsCompleted}");
            Console.WriteLine($"Task Status: {mandelbrotTask.Status}");

            stopwatch.Stop();
            Console.WriteLine($"Execution Time: {stopwatch.ElapsedMilliseconds} ms");

            bitmap.Save(outputFile);
            Console.WriteLine($"Mandelbrot set saved to {outputFile}");
        }
        catch (AggregateException ex) when (ex.InnerExceptions[0] is TaskCanceledException)
        {
            Console.WriteLine("Task was cancelled before completion.");
        }
    }

    static int ComputeMandelbrot(double a, double b, int maxIterations)
    {
        double x = 0;
        double y = 0;
        int iterations = 0;

        while (x * x + y * y <= 4 && iterations < maxIterations)
        {
            double tempX = x * x - y * y + a;
            y = 2 * x * y + b;
            x = tempX;
            iterations++;
        }

        return iterations;
    }
    
}

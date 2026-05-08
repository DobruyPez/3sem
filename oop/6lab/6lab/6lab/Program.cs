using System;
using System.Diagnostics;
using System.IO;

public class CustomException : Exception
{
    public CustomException(string message) : base(message) { }
}
public class InvalidDataException : CustomException
{
    public InvalidDataException(string message) : base(message) { }
}
public class FileProcessingException : CustomException
{
    public FileProcessingException(string message) : base(message) { }
}
public class IndexOutOfBoundsException : CustomException
{
    public IndexOutOfBoundsException(string message) : base(message) { }
}

public interface ILogger
{
    void Log(string message);
}

public class FileLogger : ILogger
{
    private readonly string _filePath;

    public FileLogger(string filePath)
    {
        try
        {
            if (!File.Exists(filePath))
                throw new FileProcessingException($"File not found: {filePath}");

            _filePath = filePath;
        }
        catch (FileProcessingException ex)
        {
            Console.WriteLine("Error in ReadFile: " + ex.Message);
            throw;
        }
    }

    public void Log(string message)
    {
        File.AppendAllText(_filePath, $"{DateTime.Now}, INFO: {message}\n");
    }
}

public class ConsoleLogger : ILogger
{
    public void Log(string message)
    {
        Console.WriteLine($"{DateTime.Now}, INFO: {message}");
    }
}

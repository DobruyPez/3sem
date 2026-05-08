using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;


namespace Lab_14
{
    static public class GetProcess
    {
        public static void GetAllProcess()
        {
            var process = Process.GetCurrentProcess();
            Console.WriteLine($"Текущий процесс:\nID: {process.Id} Имя: {process.ProcessName}  Используемая виртуальная память: {process.VirtualMemorySize64}");
            Console.WriteLine($"---------------------------");

            foreach (Process proces in Process.GetProcesses())
            {
                try
                {
                    Console.WriteLine($"ID: {proces.Id}  Имя: {proces.ProcessName}");

                    try
                    {
                        Console.WriteLine($"Приоритет: {proces.BasePriority}  Время: {proces.StartTime}  " +
                            $"Общее время использования: {proces.UserProcessorTime}");
                    }
                    catch (Exception innerEx)
                    {
                        Console.WriteLine($"Не удалось получить дополнительные данные: {innerEx.Message}");
                    }
                }
                catch (Exception ex)
                {
                    Console.WriteLine($"Не удалось получить данные процесса: {ex.Message}");
                }
            }
        }
    }
}

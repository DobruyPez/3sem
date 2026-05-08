using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace _11lab
{
    internal class Program
    {
        static void Main()
        {
            string sampleClassName = "_11lab.SampleClass";
            SampleClass sampleClass = global::SampleClass.Create<SampleClass>();
            Console.WriteLine("SampleClass odject: " + sampleClass.ToString());

            // Получение имени сборки
            Console.WriteLine(global::SampleClass.GetAssemblyName(sampleClassName));

            // Проверка наличия публичных конструкторов
            Console.WriteLine(global::SampleClass.HasPublicConstructors(sampleClassName));

            // Список публичных методов
            foreach (var method in global::SampleClass.GetPublicMethods(sampleClassName))
            {
                Console.WriteLine($"Method: {method}");
            }

            // Поля и свойства
            foreach (var member in global::SampleClass.GetFieldsAndProperties(sampleClassName))
            {
                Console.WriteLine(member);
            }

            // Реализованные интерфейсы
            foreach (var implementedInterface in global::SampleClass.GetImplementedInterfaces(sampleClassName))
            {
                Console.WriteLine($"Interface: {implementedInterface}");
            }

            // Методы с определенным типом параметра
            foreach (var method in global::SampleClass.GetMethodsWithParameterType(sampleClassName, "String"))
            {
                Console.WriteLine($"Method with String parameter: {method}");
            }

            // Вызов метода
            var sampleObject = new SampleClass();
            global::SampleClass.InvokeMethod(sampleObject, "Print", new object[] { "Hello from Reflector!" });
        }

    }
}

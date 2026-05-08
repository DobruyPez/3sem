using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Reflection;

public static class SampleClass
{
    // a. Определение имени сборки, в которой определен класс
    public static string GetAssemblyName(string className)
    {
        Type? type = Type.GetType(className);
        if (type == null) throw new ArgumentException("Класс не найден.");
        return type.Assembly.FullName ?? "Имя сборки недоступно.";
    }

    // b. Проверка наличия публичных конструкторов
    public static bool HasPublicConstructors(string className)
    {
        Type? type = Type.GetType(className);
        if (type == null) throw new ArgumentException("Класс не найден.");
        return type.GetConstructors(BindingFlags.Public | BindingFlags.Instance).Any();
    }

    // c. Извлечение всех общедоступных публичных методов класса
    public static IEnumerable<string> GetPublicMethods(string className)
    {
        Type? type = Type.GetType(className);
        if (type == null) throw new ArgumentException("Класс не найден.");
        return type.GetMethods(BindingFlags.Public | BindingFlags.Instance | BindingFlags.Static)
                   .Select(m => m.Name);
    }

    // d. Получение информации о полях и свойствах класса
    public static IEnumerable<string> GetFieldsAndProperties(string className)
    {
        Type? type = Type.GetType(className);
        if (type == null) throw new ArgumentException("Класс не найден.");
        var fields = type.GetFields(BindingFlags.Public | BindingFlags.Instance | BindingFlags.Static)
                         .Select(f => $"Field: {f.Name}");
        var properties = type.GetProperties(BindingFlags.Public | BindingFlags.Instance | BindingFlags.Static)
                             .Select(p => $"Property: {p.Name}");
        return fields.Concat(properties);
    }

    // e. Получение всех реализованных классом интерфейсов
    public static IEnumerable<string> GetImplementedInterfaces(string className)
    {
        Type? type = Type.GetType(className);
        if (type == null) throw new ArgumentException("Класс не найден.");
        return type.GetInterfaces().Select(i => i.Name);
    }

    // f. Вывод имен методов, содержащих заданный тип параметра
    public static IEnumerable<string> GetMethodsWithParameterType(string className, string parameterTypeName)
    {
        Type? type = Type.GetType(className);
        if (type == null) throw new ArgumentException("Класс не найден.");
        return type.GetMethods(BindingFlags.Public | BindingFlags.Instance | BindingFlags.Static)
                   .Where(m => m.GetParameters().Any(p => p.ParameterType.Name == parameterTypeName))
                   .Select(m => m.Name);
    }

    // g. Метод Invoke, вызывающий метод с параметрами из файла или сгенерированными значениями
    public static object InvokeMethod(object obj, string methodName, object[] parameters)
    {
        MethodInfo? method = obj.GetType().GetMethod(methodName);
        if (method == null) throw new ArgumentException("Метод не найден.");
        return method.Invoke(obj, parameters);
    }

    public static T Create<T>(params object[] parameters)
    {
        Type type = typeof(T);

        // Получаем конструктор с заданными параметрами
        ConstructorInfo? constructor = type.GetConstructor(
            BindingFlags.Public | BindingFlags.Instance,
            null,
            parameters.Select(p => p.GetType()).ToArray(),
            null
        );

        if (constructor == null)
        {
            throw new ArgumentException($"Подходящий публичный конструктор для типа {type.Name} не найден.");
        }

        return (T)constructor.Invoke(parameters);
    }
}

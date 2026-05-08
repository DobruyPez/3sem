using System;
using System.Collections.Generic;
using System.IO;
using System.Runtime.Serialization;
using System.Runtime.Serialization.Formatters.Binary;
using System.Text.Json;
using System.Xml;
using System.Xml.Serialization;

// Интерфейс для сериализации
public interface ISerializer
{
    void Serialize<T>(T obj, string filePath);
    T Deserialize<T>(string filePath);
}

// Binary-сериализатор
public class BinarySerializer : ISerializer
{
    public void Serialize<T>(T obj, string filePath)
    {
        IFormatter formatter = new BinaryFormatter();
        using (FileStream stream = new FileStream(filePath, FileMode.Create))
        {
            formatter.Serialize(stream, obj);
        }
    }

    public T Deserialize<T>(string filePath)
    {
        IFormatter formatter = new BinaryFormatter();
        using (FileStream stream = new FileStream(filePath, FileMode.Open))
        {
            return (T)formatter.Deserialize(stream);
        }
    }
}

// JSON-сериализатор
public class JsonSerializer : ISerializer
{
    public void Serialize<T>(T obj, string filePath)
    {
        var options = new JsonSerializerOptions { WriteIndented = true };
        File.WriteAllText(filePath, System.Text.Json.JsonSerializer.Serialize(obj, options));
    }

    public T Deserialize<T>(string filePath)
    {
        return System.Text.Json.JsonSerializer.Deserialize<T>(File.ReadAllText(filePath));
    }

    public void SerializeCollection<T>(IEnumerable<T> collection, string filePath)
    {
        var options = new JsonSerializerOptions { WriteIndented = true };
        File.WriteAllText(filePath, System.Text.Json.JsonSerializer.Serialize(collection, options));
    }
    public List<T> DeserializeCollection<T>(string filePath)
    {
        return System.Text.Json.JsonSerializer.Deserialize<List<T>>(File.ReadAllText(filePath));
    }

}

// XML-сериализатор
public class XmlSerializerCustom : ISerializer
{
    public void Serialize<T>(T obj, string filePath)
    {
        // Определяем реальный тип объекта для использования его имени в качестве тега
        var serializer = new XmlSerializer(obj.GetType());
        using (FileStream stream = new FileStream(filePath, FileMode.Create))
        {
            serializer.Serialize(stream, obj);
        }
    }

    public T Deserialize<T>(string filePath)
    {
        // Загружаем XML-документ и получаем имя корневого тега
        XmlDocument xmlDoc = new XmlDocument();
        xmlDoc.Load(filePath);

        string rootElementName = xmlDoc.DocumentElement.Name;

        // Сопоставляем имя тега с типами
        Type targetType = rootElementName switch
        {
            "Scanner" => typeof(Scanner),
            "Tablet" => typeof(Tablet),
            "Computer" => typeof(Computer),
            _ => throw new InvalidOperationException($"Unexpected root element: {rootElementName}")
        };

        // Создаём XmlSerializer для конкретного типа
        var serializer = new XmlSerializer(targetType);

        using (FileStream stream = new FileStream(filePath, FileMode.Open))
        {
            // Десериализуем объект и приводим его к типу T
            object deserializedObject = serializer.Deserialize(stream);

            if (deserializedObject is T result)
            {
                return result;
            }

            throw new InvalidCastException($"Cannot cast {deserializedObject.GetType()} to {typeof(T)}");
        }
    }
}
object someValue = "str";  // Присвоим значение типа int
string strValue = someValue as string;  // Попробуем привести к строке

if (someValue is string)
{
    Console.WriteLine("someValue is a string.");
}
else
{
    Console.WriteLine("someValue is not a string.");
}

if (strValue != null)
{
    Console.WriteLine($"strValue: {strValue}");
}
else
{
    Console.WriteLine("someValue could not be cast to a string using 'as'.");
}

public partial class Novel
{
    public override string ToString()
    {
        return $"{Type}: {Name}, Price: {Price}, Publish Date: {PublishDate}";
    }
}

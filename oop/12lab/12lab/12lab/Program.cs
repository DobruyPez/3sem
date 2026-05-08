using System;
using System.IO;
using System.IO.Compression;
using System.Linq;

public class DSVLog
{
    private readonly string logFilePath = "dsvlogfile.txt";

    public void LogAction(string action, string details)
    {
        string logEntry = $"{DateTime.Now}: {action} - {details}";
        using (StreamWriter writer = new StreamWriter(logFilePath, true))
        {
            writer.WriteLine(logEntry);
        }
    }
}

public class DSVDiskInfo
{
    private readonly DSVLog log;

    public DSVDiskInfo(DSVLog logger)
    {
        log = logger;
    }

    public void DisplayDiskInfo()
    {
        foreach (DriveInfo drive in DriveInfo.GetDrives())
        {
            if (drive.IsReady)
            {
                string info = $"Name: {drive.Name}\nVolume Label: {drive.VolumeLabel}\nFile System: {drive.DriveFormat}\nTotal Size: {drive.TotalSize} bytes\nAvailable Space: {drive.AvailableFreeSpace} bytes\n";
                Console.WriteLine(info);
                log.LogAction("DisplayDiskInfo", $"Disk {drive.Name} info displayed.");
            }
        }
    }
}

public class DSVFileInfo
{
    private readonly DSVLog log;

    public DSVFileInfo(DSVLog logger)
    {
        log = logger;
    }

    public void DisplayFileInfo(string filePath)
    {
        if (File.Exists(filePath))
        {
            FileInfo fileInfo = new FileInfo(filePath);
            string info = $"Full Path: {fileInfo.FullName}\nName: {fileInfo.Name}\nExtension: {fileInfo.Extension}\nSize: {fileInfo.Length} bytes\nCreation Time: {fileInfo.CreationTime}\nLast Modified: {fileInfo.LastWriteTime}\n";
            Console.WriteLine(info);
            log.LogAction("DisplayFileInfo", $"File {filePath} info displayed.");
        }
        else
        {
            Console.WriteLine("File does not exist.");
            log.LogAction("DisplayFileInfo", $"File {filePath} does not exist.");
        }
    }
}

public class DSVDirInfo
{
    private readonly DSVLog log;

    public DSVDirInfo(DSVLog logger)
    {
        log = logger;
    }

    public void DisplayDirInfo(string dirPath)
    {
        if (Directory.Exists(dirPath))
        {
            DirectoryInfo dirInfo = new DirectoryInfo(dirPath);
            string info = $"Number of Files: {dirInfo.GetFiles().Length}\nNumber of Subdirectories: {dirInfo.GetDirectories().Length}\nCreation Time: {dirInfo.CreationTime}\nParent Directory: {dirInfo.Parent?.FullName}\n";
            Console.WriteLine(info);
            log.LogAction("DisplayDirInfo", $"Directory {dirPath} info displayed.");
        }
        else
        {
            Console.WriteLine("Directory does not exist.");
            log.LogAction("DisplayDirInfo", $"Directory {dirPath} does not exist.");
        }
    }
}

public class DSVFileManager
{
    private readonly DSVLog log;

    public DSVFileManager(DSVLog logger)
    {
        log = logger;
    }

    public void ManageFiles(string diskPath, string extension)
    {
        string inspectDir = Path.Combine(diskPath, "DSVInspect");
        string filesDir = Path.Combine(diskPath, "DSVFiles");
        Directory.CreateDirectory(inspectDir);
        Directory.CreateDirectory(filesDir);
        log.LogAction("ManageFiles", "Directories DSVInspect and DSVFiles created.");

        string dirInfoFile = Path.Combine(inspectDir, "dsvdirinfo.txt");
        using (StreamWriter writer = new StreamWriter(dirInfoFile))
        {
            foreach (string file in Directory.GetFiles(diskPath))
            {
                writer.WriteLine(file);
            }
        }
        log.LogAction("ManageFiles", "Directory info written to dsvdirinfo.txt.");

        string copiedFile = Path.Combine(inspectDir, "dsvdirinfo_copy.txt");
        File.Copy(dirInfoFile, copiedFile);
        File.Delete(dirInfoFile);
        log.LogAction("ManageFiles", "dsvdirinfo.txt copied and original deleted.");

        foreach (string file in Directory.GetFiles(diskPath, "*" + extension))
        {
            File.Copy(file, Path.Combine(filesDir, Path.GetFileName(file)));
        }
        log.LogAction("ManageFiles", "Files with extension copied to DSVFiles directory.");

        string zipFile = Path.Combine(inspectDir, "DSVFiles.zip");
        ZipFile.CreateFromDirectory(filesDir, zipFile);
        log.LogAction("ManageFiles", "DSVFiles directory zipped.");

        string extractDir = Path.Combine(inspectDir, "ExtractedFiles");
        ZipFile.ExtractToDirectory(zipFile, extractDir);
        log.LogAction("ManageFiles", "Zipped files extracted to ExtractedFiles directory.");
    }
}

class Program
{
    static void Main()
    {
        DSVLog log = new DSVLog();
        log.LogAction("Start Program", "Program initialized");

        DSVDiskInfo diskInfo = new DSVDiskInfo(log);
        diskInfo.DisplayDiskInfo();

        DSVFileInfo fileInfo = new DSVFileInfo(log);
        fileInfo.DisplayFileInfo("D:\\laby\\3_sem\\oop\\12lab\\12lab\\12lab\\bin\\Debug\\net8.0\\dsvlogfile.txt");

        DSVDirInfo dirInfo = new DSVDirInfo(log);
        dirInfo.DisplayDirInfo("D:\\laby");

        DSVFileManager fileManager = new DSVFileManager(log);
        fileManager.ManageFiles("C:\\", ".txt");

        log.LogAction("End Program", "Program terminated");
    }
}
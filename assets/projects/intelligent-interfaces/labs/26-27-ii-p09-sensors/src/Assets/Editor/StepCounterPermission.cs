#if UNITY_ANDROID
using System.IO;
using System.Xml;
using UnityEditor.Android;

public class StepCounterPermission : IPostGenerateGradleAndroidProject
{
    private const string ActivityPermission = "android.permission.ACTIVITY_RECOGNITION";
    private const string AndroidNamespace = "http://schemas.android.com/apk/res/android";

    public int callbackOrder => 1;

    public void OnPostGenerateGradleAndroidProject(string path)
    {
        string manifest = Path.Combine(path, "src", "main", "AndroidManifest.xml");
        var xml = new XmlDocument();
        xml.Load(manifest);

        foreach (XmlNode node in xml.DocumentElement.SelectNodes("uses-permission"))
        {
            if (((XmlElement)node).GetAttribute("name", AndroidNamespace) == ActivityPermission) return;
        }

        XmlElement element = xml.CreateElement("uses-permission");
        element.SetAttribute("name", AndroidNamespace, ActivityPermission);
        xml.DocumentElement.AppendChild(element);
        xml.Save(manifest);
    }
}
#endif

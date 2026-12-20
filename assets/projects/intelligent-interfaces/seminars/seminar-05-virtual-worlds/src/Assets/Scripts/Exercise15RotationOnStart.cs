using UnityEngine;

public class Exercise15RotationOnStart : MonoBehaviour
{
    public Vector3 rotation = new Vector3(0, 45, 30);
    string text;

    void Start()
    {
        Debug.Log(MatrixFormatter.Format(transform.localToWorldMatrix, "M before rotating"));
        transform.Rotate(rotation, Space.World);
        text = MatrixFormatter.Format(transform.localToWorldMatrix, $"M after rotating {rotation}");
        Debug.Log(text);
    }

    void OnGUI() => GUI.Label(new Rect(10, 10, 600, 200), text);
}

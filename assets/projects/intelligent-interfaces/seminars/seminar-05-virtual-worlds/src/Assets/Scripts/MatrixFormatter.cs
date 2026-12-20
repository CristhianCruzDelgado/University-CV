using UnityEngine;

public static class MatrixFormatter
{
    public static string Format(Matrix4x4 m, string name = "")
    {
        string s = string.IsNullOrEmpty(name) ? "" : name + " =\n";
        for (int r = 0; r < 4; r++)
            s += string.Format("| {0,9:F4} {1,9:F4} {2,9:F4} {3,9:F4} |\n",
                               m[r, 0], m[r, 1], m[r, 2], m[r, 3]);
        return s;
    }

    public static string Format(Vector4 v) =>
        string.Format("({0:F4}, {1:F4}, {2:F4}, {3:F4})", v.x, v.y, v.z, v.w);

    public static string Format(Vector3 v) =>
        string.Format("({0:F4}, {1:F4}, {2:F4})", v.x, v.y, v.z);
}

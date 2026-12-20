using UnityEngine;

// Turns the Plane into a chessboard with squares of a known size, to measure the
// speed of the character by eye (squares per second = m/s).
public class Checkerboard : MonoBehaviour
{
    [SerializeField] private float squareSize = 1f;
    [SerializeField] private int squaresPerSide = 100;
    [SerializeField] private Color colorA = Color.white;
    [SerializeField] private Color colorB = new Color(0.2f, 0.2f, 0.2f);

    private void Start()
    {
        // The Plane of Unity measures 10 x 10 units with scale 1.
        float side = squareSize * squaresPerSide;
        transform.localScale = new Vector3(side / 10f, 1f, side / 10f);

        Texture2D texture = new Texture2D(2, 2);
        texture.SetPixels(new[] { colorA, colorB, colorB, colorA });
        texture.filterMode = FilterMode.Point;
        texture.wrapMode = TextureWrapMode.Repeat;
        texture.Apply();

        Material material = GetComponent<Renderer>().material;
        material.color = Color.white;
        material.mainTexture = texture;
        // The texture has 2x2 squares, so it is repeated half as many times.
        material.mainTextureScale = new Vector2(squaresPerSide / 2f, squaresPerSide / 2f);
    }
}

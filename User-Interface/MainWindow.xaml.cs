using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;

namespace User_Interface
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        public MainWindow()
        {
            InitializeComponent();
        }

        private void PlotButton_Click(object sender, RoutedEventArgs e)
        {
            DrawGraph();
        }

        private void GraphCanvas_SizeChanged(object sender, SizeChangedEventArgs e)
        {
            DrawGraph();
        }

        private void DrawGraph()
        {
            GraphCanvas.Children.Clear();

            if (!double.TryParse(InputMinX.Text, out double minX)) minX = -10;
            if (!double.TryParse(InputMaxX.Text, out double maxX)) maxX = 10;
            if (!double.TryParse(InputMinY.Text, out double minY)) minY = -10;
            if (!double.TryParse(InputMaxY.Text, out double maxY)) maxY = 10;

            double width = GraphCanvas.ActualWidth;
            double height = GraphCanvas.ActualHeight;

            if (width == 0 || height == 0) return;

            // Draw Axes
            DrawLine(minX, 0, maxX, 0, Brushes.Black, 1, minX, maxX, minY, maxY, width, height); // X Axis
            DrawLine(0, minY, 0, maxY, Brushes.Black, 1, minX, maxX, minY, maxY, width, height); // Y Axis

            string expression = InputExpression.Text;
            if (string.IsNullOrWhiteSpace(expression)) return;

            // Check if DLL is available
            try
            {
                // Test call to ensure DLL is loaded
                NativeMethods.Calculate("0", 0); 
            }
            catch (DllNotFoundException)
            {
                MessageBox.Show("Graphing-Calculator.dll not found. Please ensure the DLL is in the same directory as the executable.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return;
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Error loading DLL: {ex.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return;
            }

            // Plot Function
            Polyline polyline = new Polyline
            {
                Stroke = Brushes.Blue,
                StrokeThickness = 2
            };

            double step = (maxX - minX) / width; // One point per pixel width
            
            for (double x = minX; x <= maxX; x += step)
            {
                try
                {
                    double y = NativeMethods.Calculate(expression, x);
                    
                    // Simple check for valid numbers
                    if (double.IsNaN(y) || double.IsInfinity(y)) continue;

                    Point p = ToCanvasCoordinates(x, y, minX, maxX, minY, maxY, width, height);
                    
                    // Optimization: Don't add points way off screen
                    if (p.Y < -height || p.Y > height * 2) continue;

                    polyline.Points.Add(p);
                }
                catch
                {
                    // Ignore calculation errors
                }
            }

            GraphCanvas.Children.Add(polyline);
        }

        private void DrawLine(double x1, double y1, double x2, double y2, Brush brush, double thickness, double minX, double maxX, double minY, double maxY, double width, double height)
        {
            Point p1 = ToCanvasCoordinates(x1, y1, minX, maxX, minY, maxY, width, height);
            Point p2 = ToCanvasCoordinates(x2, y2, minX, maxX, minY, maxY, width, height);

            Line line = new Line
            {
                X1 = p1.X,
                Y1 = p1.Y,
                X2 = p2.X,
                Y2 = p2.Y,
                Stroke = brush,
                StrokeThickness = thickness
            };
            GraphCanvas.Children.Add(line);
        }

        private Point ToCanvasCoordinates(double x, double y, double minX, double maxX, double minY, double maxY, double width, double height)
        {
            double canvasX = (x - minX) / (maxX - minX) * width;
            double canvasY = height - (y - minY) / (maxY - minY) * height;
            return new Point(canvasX, canvasY);
        }
    }
}
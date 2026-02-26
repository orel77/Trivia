using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace ClientGUI
{
    public partial class AddQuestionsWindow : Window
    {
        private bool _isPlaying;
        private MenuWindow _menuWindow;

        public AddQuestionsWindow(bool isPlaying, MenuWindow menuWindow, double left, double top)
        {
            InitializeComponent();
            _isPlaying = isPlaying;
            _menuWindow = menuWindow;
            Left = left;
            Top = top;
            this.Loaded += AddQuestionsWindow_Loaded;
        }

        private void AddQuestionsWindow_Loaded(object sender, RoutedEventArgs e)
        {
            UpdateMusicButton();
        }

        private void UpdateMusicButton()
        {
            var app = (App)Application.Current;
            var musicImage = (Image)btnMusic.Template.FindName("MusicImage", btnMusic);

            if (_isPlaying)
            {
                app.MediaPlayer.Play();
                musicImage.Source = new BitmapImage(new Uri("/Images/sound_on.png", UriKind.Relative));
            }
            else
            {
                app.MediaPlayer.Pause();
                musicImage.Source = new BitmapImage(new Uri("/Images/sound_off.png", UriKind.Relative));
            }
        }

        private void btnMusic_Click(object sender, RoutedEventArgs e)
        {
            var app = (App)Application.Current;

            if (_isPlaying)
            {
                app.MediaPlayer.Pause();
            }
            else
            {
                app.MediaPlayer.Play();
            }
            _isPlaying = !_isPlaying;
            UpdateMusicButton();
        }

        private void Window_MouseDown(object sender, MouseButtonEventArgs e)
        {
            if (e.LeftButton == MouseButtonState.Pressed)
                DragMove();
        }

        private void btnMin_Click(object sender, RoutedEventArgs e)
        {
            WindowState = WindowState.Minimized;
        }

        private void btnClose_Click(object sender, RoutedEventArgs e)
        {
            Application.Current.Shutdown();

        }

        private void btnAdd_Click(object sender, RoutedEventArgs e)
        {
            int correctA = 0;
            if (rbAnswer1.IsChecked == true)
                correctA = 1;
            if (rbAnswer1.IsChecked == true)
                correctA = 2;
            else if (rbAnswer1.IsChecked == true)
                correctA = 3;
            else
                correctA = 4;

            byte[] requestData = JsonPacketSerializer.SerializeAddQuestionRequest((byte)enumId.ADD_QUESTION_REQ, txtQuestion.Text, txtAnswer1.Text, txtAnswer2.Text, txtAnswer3.Text, txtAnswer4.Text, correctA);
            var app = (App)Application.Current;     // Access the SocketManager from the App instance
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.ADD_QUESTION_RES)
            {
                txtQuestion.Text = string.Empty;
                txtAnswer1.Text = string.Empty;
                txtAnswer2.Text = string.Empty;
                txtAnswer3.Text = string.Empty;
                txtAnswer4.Text = string.Empty;

                rbAnswer1.IsChecked = true;
                MessageBox.Show("Added question seqsessfully", "Add Question", MessageBoxButton.OK);
            }
            else if (responseCode == (byte)enumId.ERROR_MSG)
            {
                // Deserialize the error response
                string errorMessage = JsonPacketDeserializer.DeserializeErrorResponse(responseData);
                MessageBox.Show(errorMessage, "Login Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
            else
            {
                // Handle unexpected response codes
                MessageBox.Show("Unexpected response from server.", "Login Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void btnReturn_Click(object sender, RoutedEventArgs e)
        {
            _menuWindow.changePlayingVar(_isPlaying);
            _menuWindow.Show();
            Close();
            _menuWindow.UpdateMusicButton();
        }

        private void btnReset_Click(object sender, RoutedEventArgs e)
        {
            txtQuestion.Text = string.Empty;
            txtAnswer1.Text = string.Empty;
            txtAnswer2.Text = string.Empty;
            txtAnswer3.Text = string.Empty;
            txtAnswer4.Text = string.Empty;

            rbAnswer1.IsChecked = true;
        }
    }
}

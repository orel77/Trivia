using Newtonsoft.Json;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Net.Http;
using System.Reflection.Metadata;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Markup;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace ClientGUI
{
    /// <summary>
    /// Interaction logic for StatisticsWindow.xaml
    /// </summary>
    public partial class StatisticsWindow : Window
    {
        private bool isPlaying;
        private MenuWindow _menuWindow;

        public StatisticsWindow(bool isPlaying, MenuWindow menuWindow, double left, double top)
        {
            InitializeComponent();
            this.isPlaying = isPlaying;
            _menuWindow = menuWindow;
            Loaded += StatisticsWindow_Loaded;
            Left = left;
            Top = top;
            LoadStatistics();
        }


        private void LoadStatistics()
        {
            byte[] requestData = { (byte)enumId.GET_HIGH_SCORE_REQ };
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
             byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.GET_HIGH_SCORE_RES)
            {
                List<Score> highScores = JsonPacketDeserializer.DeserializeGetHighScoreResponse(responseData);

                StatisticsListView.DataContext = highScores;
            }
            else if (responseCode == (byte)enumId.ERROR_MSG)
            {
                string errorMessage = JsonPacketDeserializer.DeserializeErrorResponse(responseData);
                Dispatcher.Invoke(() =>
                {
                    MessageBox.Show(errorMessage, "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                });
            }
            else
            {
                Dispatcher.Invoke(() =>
                {
                    MessageBox.Show("Unexpected response from server.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                });
            }
        }


        private void StatisticsWindow_Loaded(object sender, RoutedEventArgs e)
        {
            UpdateMusicButton();
        }

        private void UpdateMusicButton()
        {
            var app = (App)Application.Current;
            var musicImage = (Image)btnMusic.Template.FindName("MusicImage", btnMusic);

            if (isPlaying)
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

            if (isPlaying)
            {
                app.MediaPlayer.Pause();
            }
            else
            {
                app.MediaPlayer.Play();
            }
            isPlaying = !isPlaying;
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

        private void btnReturnToMenu_Click(object sender, RoutedEventArgs e)
        {

           
            _menuWindow.changePlayingVar(isPlaying);
            _menuWindow.Show(); 
            Close();
            _menuWindow.UpdateMusicButton();
        }
    }
}

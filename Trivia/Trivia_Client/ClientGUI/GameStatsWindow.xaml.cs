using System;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace ClientGUI
{
    public partial class GameStatsWindow : Window
    {
        private bool isPlaying;
        private MenuWindow _menuWindow;

        public GameStatsWindow(bool isPlaying, MenuWindow menuWindow, double top, double left)
        {
            this.isPlaying = isPlaying;
            _menuWindow = menuWindow;
            this.Left = left;
            this.Top = top;
            InitializeComponent();
            this.Loaded += GameStatsWindow_Loaded;
        }

        private async void GameStatsWindow_Loaded(object sender, RoutedEventArgs e)
        {
            UpdateMusicButton();
            await ShowCalculatingAnimation();
            LoadGameResults();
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
            byte[] requestData = { (byte)enumId.LEAVE_GAME_REQ };
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.LEAVE_GAME_RES)
            {
                app.MediaPlayer.Stop();
                app.MediaPlayer.Open(new Uri("music/bosa.mp3", UriKind.Relative));
            
                _menuWindow.changePlayingVar(isPlaying);
                _menuWindow.Show();
                _menuWindow.UpdateMusicButton(); 
                Close();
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

        private async Task ShowCalculatingAnimation()
        {
            CalculatingTextBlock.Visibility = Visibility.Visible;

            string[] dots = { ".", "..", "...", "...." };
            for (int i = 0; i < 5; i++)
            {
                foreach (var dot in dots)
                {
                    CalculatingTextBlock.Text = $"Calculating{dot}";
                    await Task.Delay(250);
                }
            }

            btnReturnToMenu.Visibility = Visibility.Visible;
            CalculatingTextBlock.Visibility = Visibility.Collapsed;
        }

        private async void LoadGameResults()
        {
            byte[] requestData = { (byte)enumId.GET_GAME_RESULTS_REQ };
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = await Task.Run(() => app.SocketManager.ReceiveData());
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.GET_GAME_RESULTS_RES)
            {
                GetGameResultsResponse gameResults = JsonPacketDeserializer.DeserializeGameResultsResponse(responseData);
                Dispatcher.Invoke(() =>
                {
                    StatisticsListView.ItemsSource = gameResults.PlayerResults.Select((result, index) => new
                    {
                        Rank = index + 1,
                        Username = result.Username,
                        FinalScore = ((int)result.FinalScore)
                    }).ToList();
                });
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
    }
}



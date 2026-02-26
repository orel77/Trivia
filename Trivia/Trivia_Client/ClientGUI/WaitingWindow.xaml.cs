using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Timers;
using Newtonsoft.Json.Linq;

namespace ClientGUI
{
    public partial class WaitingWindow : Window
    {
        private bool isPlaying;
        private MenuWindow _menuWindow;
        private Timer timer;
        private string _roomName;
        private bool _ifAdmin;
        private bool isMessageBoxShown = false;
        private int timePerQustion;
        private int NumOfQuestionsInGame;

        public WaitingWindow(bool isPlaying, MenuWindow menuWindow, double left, double top, string roomName, bool ifAdmin, int NumOfQuestionsInGame, int timePerQustion)
        {
            InitializeComponent();
            this.NumOfQuestionsInGame = NumOfQuestionsInGame;
            this.timePerQustion = timePerQustion;
            this.isPlaying = isPlaying;
            this.Loaded += CreateWatingWindow_Loaded;
            this.Left = left;
            this.Top = top;
            this._ifAdmin = ifAdmin;
            _menuWindow = menuWindow;
            timer = new Timer
            {
                Interval = 3000
            };
            timer.Elapsed += Timer_Elapsed;
            timer.Start();

            _roomName = roomName;
            RoomNameTextBlock.Text = _roomName;
            StartGameButton.Visibility = _ifAdmin ? Visibility.Visible : Visibility.Collapsed;
            LeaveGameButton.Visibility = _ifAdmin ? Visibility.Collapsed : Visibility.Visible;
            StopGameButton.Visibility = _ifAdmin ? Visibility.Visible : Visibility.Collapsed;
        }

        private void CreateWatingWindow_Loaded(object sender, RoutedEventArgs e)
        {
            UpdateMusicButton();
            RequestPlayers();
        }

        private void Timer_Elapsed(object sender, ElapsedEventArgs e)
        {
            RequestPlayers();
        }

        private void RequestPlayers()
        {
            try
            {
                byte[] requestData = { (byte)enumId.GET_ROOM_STATE_REQ };
                var app = (App)Application.Current;
                app.SocketManager.SendData(requestData);
                byte[] responseData = app.SocketManager.ReceiveData();
                HandleResponse(responseData);
            }
            catch (Exception ex)
            {
                Dispatcher.Invoke(() =>
                {
                    if (!isMessageBoxShown) //against spam
                    {
                        MessageBox.Show($"Failed to request players in room: {ex.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                        isMessageBoxShown = true;
                    }
                });
            }

        }

        private void HandleResponse(byte[] responseData)
        {
            byte responseCode = responseData[0];
            if (responseCode == (byte)enumId.GET_ROOM_STATE_RES)
            {
                var roomStateResponse = JsonPacketDeserializer.DeserializeGetRoomStateResponse(responseData);
                checkGameState(roomStateResponse.status);
                var players = roomStateResponse.players.Split(',').ToList();
                Dispatcher.Invoke(() => PopulatePlayerList(players.ToArray()));
            }
            else if (responseCode == (byte)enumId.ERROR_MSG)
            {
                string errorMessage = JsonPacketDeserializer.DeserializeErrorResponse(responseData);
                Dispatcher.Invoke(() =>
                {
                    if (!isMessageBoxShown) //against spam
                    {
                        MessageBox.Show(errorMessage, "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                        isMessageBoxShown = true;
                    }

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

        private void PopulatePlayerList(string[] players)
        {
            playerListPanel.Children.Clear();

            for (int i = 0; i < players.Length; i++)
            {
                StackPanel playerPanel = new StackPanel { Orientation = Orientation.Horizontal, Margin = new Thickness(5) };

                Image playerIcon = new Image
                {
                    Source = new BitmapImage(new Uri("pack://application:,,,/Images/user - Copy.png")),
                    Width = 24,
                    Height = 24,
                    Margin = new Thickness(0, 0, 5, 0)
                };
                playerPanel.Children.Add(playerIcon);

                TextBlock playerName = new TextBlock
                {
                    Text = players[i],
                    VerticalAlignment = VerticalAlignment.Center,
                    Foreground = Brushes.White
                };
                playerPanel.Children.Add(playerName);

                if (i == 0)
                {
                    Image adminCrown = new Image
                    {
                        Source = new BitmapImage(new Uri("pack://application:,,,/Images/adminCrown.png")),
                        Width = 16,
                        Height = 16,
                        Margin = new Thickness(5, 0, 0, 0)
                    };
                    playerPanel.Children.Add(adminCrown);
                }

                playerListPanel.Children.Add(playerPanel);
            }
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

        private void StartGameButton_Click(object sender, RoutedEventArgs e)
        {
            StartGame();
        }

        private void CancelGameButton_Click(object sender, RoutedEventArgs e)
        {
            CancelGame();
        }

        private void LeaveGameButton_Click(object sender, RoutedEventArgs e)
        {
            LeaveGame();
        }

        private void StartGame()
        {
            try
            {
                byte[] requestData = { (byte)enumId.START_ROOM_REQ };
                var app = (App)Application.Current;
                app.SocketManager.SendData(requestData);
                byte[] responseData = app.SocketManager.ReceiveData();
                HandleStartGameResponse(responseData);
            }
            catch (Exception ex)
            {
                Dispatcher.Invoke(() =>
                {
                    MessageBox.Show($"Failed to start game: {ex.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                });
            }
        }

        private void HandleStartGameResponse(byte[] responseData)
        {
            byte responseCode = responseData[0];
            if (responseCode == (byte)enumId.START_ROOM_RES)
            {
                Dispatcher.Invoke(() =>
                {                   
                    double left = this.Left;
                    double top = this.Top;

                    GameWindow gameWindow = new GameWindow(NumOfQuestionsInGame, timePerQustion, isPlaying, _menuWindow, left, top);
                    gameWindow.Show(); 
                    Close();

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

        private void CancelGame()
        {
            try
            {
                byte[] requestData = { (byte)enumId.CLOSE_ROOM_REQ };
                var app = (App)Application.Current;
                app.SocketManager.SendData(requestData);
                byte[] responseData = app.SocketManager.ReceiveData();
                HandleCancelGameResponse(responseData);
            }
            catch (Exception ex)
            {
                Dispatcher.Invoke(() =>
                {
                    MessageBox.Show($"Failed to cancel game: {ex.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                });
            }
        }

        private void HandleCancelGameResponse(byte[] responseData)
        {
            byte responseCode = responseData[0];
            if (responseCode == (byte)enumId.CLOSE_ROOM_RES)
            {
                Dispatcher.Invoke(() =>
                {
                 
                   
                    _menuWindow.changePlayingVar(isPlaying);                   
                    _menuWindow.Show();
                    Close(); 
                    _menuWindow.UpdateMusicButton();
                    
                    MessageBox.Show("Game Closed!", "Info", MessageBoxButton.OK, MessageBoxImage.Information);                
                  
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

        private void LeaveGame()
        {
            try
            {
                byte[] requestData = { (byte)enumId.LEAVE_ROOM_REQ };
                var app = (App)Application.Current;
                app.SocketManager.SendData(requestData);
                byte[] responseData = app.SocketManager.ReceiveData();
                HandleLeaveGameResponse(responseData);
            }
            catch (Exception ex)
            {
                Dispatcher.Invoke(() =>
                {
                    MessageBox.Show($"Failed to leave game: {ex.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                });
            }
        }

        private void HandleLeaveGameResponse(byte[] responseData)
        {
            byte responseCode = responseData[0];
            if (responseCode == (byte)enumId.LEAVE_ROOM_RES)
            {
                Dispatcher.Invoke(() =>
                {
                   
                    _menuWindow.changePlayingVar(isPlaying);
                    _menuWindow.Show(); 
                    Close();
                    _menuWindow.UpdateMusicButton();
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

        private void checkGameState(int status)
        {
            Dispatcher.Invoke(() =>
            {
                if (status == 1)
                {
                   
                    _menuWindow.changePlayingVar(isPlaying);
                    _menuWindow.Show(); 
                    Close();
                    _menuWindow.UpdateMusicButton();
                    MessageBox.Show("Game Closed!", "Info", MessageBoxButton.OK, MessageBoxImage.Information);
                }
                else if (status == 2)
                {
                    
                    double left = this.Left;
                    double top = this.Top;

                    GameWindow gameWindow = new GameWindow(NumOfQuestionsInGame, timePerQustion, isPlaying, _menuWindow, left, top);
                    gameWindow.Show();
                    Close();
                }
            });
        }

        protected override void OnClosed(EventArgs e)
        {
            timer.Stop();
            timer.Dispose();
            base.OnClosed(e);
        }
    }
}


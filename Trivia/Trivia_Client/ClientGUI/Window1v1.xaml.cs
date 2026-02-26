using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Timers;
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

    public partial class Window1v1 : Window
    {
        private bool _isPlaying;
        private MenuWindow _menuWindow;
        private Timer timer;
        private int NumOfQuestionsInGame;
        private int timePerQustion;
        public Window1v1(bool isPlaying, MenuWindow menuWindow, double left, double top)
        {
            InitializeComponent();
            _isPlaying = isPlaying;
            _menuWindow = menuWindow;
            timer = new Timer
            {
                Interval = 3000
            };
            timer.Elapsed += Timer_Elapsed;
            timer.Start();
            this.Loaded += Window1v1_Loaded;
            this.Left = left;
            this.Top = top;


        }

        private void Timer_Elapsed(object sender, ElapsedEventArgs e)
        {
            CheckIfCanStart();
        }

        private void CheckIfCanStart()
        {
            byte[] requestData = { (byte)enumId.GET_ROOM_STATE_REQ };
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.GET_ROOM_STATE_RES)
            {
                var roomStateResponse = JsonPacketDeserializer.DeserializeGetRoomStateResponse(responseData);
                if (roomStateResponse != null)
                {
                    timePerQustion = roomStateResponse.answerTimeout;
                    NumOfQuestionsInGame = roomStateResponse.questionsCount;
                }
                checkGameState(roomStateResponse.status);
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
                if (status == 2)
                {

                    double left = this.Left;
                    double top = this.Top;

                    GameWindow gameWindow = new GameWindow(NumOfQuestionsInGame, timePerQustion, _isPlaying, _menuWindow, left, top);

                    gameWindow.Show();
                    Close();
                }
            });
        }

        private void Window1v1_Loaded(object sender, RoutedEventArgs e)
        {
            UpdateMusicButton();
            Join1v1();

        }

        private void Join1v1()
        {
            byte[] requestData = { (byte)enumId.JOIN_ROSH_BEROSH_REQ };
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.JOIN_ROSH_BEROSH_RES)
            {
                RoshBeRoshResponse rbr = JsonPacketDeserializer.Deserialize1v1(responseData);
                if (NumOfQuestionsInGame != null)
                {
                    NumOfQuestionsInGame = rbr.questionCount;
                    timePerQustion = rbr.answerTimeout;
                }
                checkGameState(rbr.status);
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

        private void btnReturnToMenu_Click(object sender, RoutedEventArgs e)
        {
            byte[] requestData = { (byte)enumId.CLOSE_ROOM_REQ };
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.CLOSE_ROOM_RES)
            {
                _menuWindow.changePlayingVar(_isPlaying);
                _menuWindow.Show();
                Close();
                _menuWindow.UpdateMusicButton();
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

        protected override void OnClosed(EventArgs e)
        {
            timer.Stop();
            timer.Dispose();
            base.OnClosed(e);
        }
    }
}


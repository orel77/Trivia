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
using System.Timers;
using Newtonsoft.Json.Linq;
using System.Windows.Threading;


namespace ClientGUI
{
    public partial class GameWindow : Window
    {
        private bool isPlaying;
        private MenuWindow _menuWindow;
        private DispatcherTimer timer;
        private int timeLeft;
        private int timePerQuestion;
        private int NumOfQuestionsInGame;
        private int count = 0;
        private bool answered = false;
        private Button clickedButton = null;

        public GameWindow(int NumOfQuestionsInGame, int timePerQuestion, bool isPlaying, MenuWindow menuWindow, double left, double top)
        {
            InitializeComponent();
            this.isPlaying = isPlaying;
            this.timePerQuestion = timePerQuestion + 1;
            this.Loaded += CreateWatingWindow_Loaded;
            this.Left = left;
            this.Top = top;
            _menuWindow = menuWindow;
            this.NumOfQuestionsInGame = NumOfQuestionsInGame;
            InitializeGameMusic();
            setQuestions();
            InitializeTimer();
        }


        private void InitializeGameMusic()
        {
            var app = (App)Application.Current;
            app.MediaPlayer.Stop();
            app.MediaPlayer.Open(new Uri("music/goon_ginius_100p.mp3", UriKind.Relative));
            app.MediaPlayer.MediaEnded += (sender, args) =>
            {
                app.MediaPlayer.Position = TimeSpan.Zero;
            };
        }


        private void InitializeTimer()
        {
            timeLeft = timePerQuestion;
            timer = new DispatcherTimer();
            timer.Interval = TimeSpan.FromSeconds(1);
            timer.Tick += Timer_Tick;
            timer.Start();
        }

        private void Timer_Tick(object sender, EventArgs e)
        {
            timeLeft--;
            TimerText.Text = timeLeft.ToString();

            if (timeLeft < 10)
            {
                TimerText.Margin = new Thickness(32, 29, 0, 0);
            }
            else
            {
                TimerText.Margin = new Thickness(27.5, 29, 0, 0);
            }

            if (timeLeft <= 5)
            {
                TimerCircle.Fill = Brushes.Red;
            }
            else
            {
                TimerCircle.Fill = Brushes.White;
            }

            if (timeLeft <= 0)
            {
                timer.Stop();
                EndDarkMode();
                FetchNextQuestion();
            }

            UpdateTimerCircle();
        }

        private void UpdateTimerCircle()
        {
            double progress = (double)timeLeft / timePerQuestion;
            TimerCircle.Opacity = progress;
        }

        private void CreateWatingWindow_Loaded(object sender, RoutedEventArgs e)
        {
            UpdateMusicButton();
        }

        private void setQuestions()
        {
            QuestionData questionData = new QuestionData();
            byte[] requestData = { (byte)enumId.GET_QUESTION_REQ };
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.GET_QUESTION_RES)
            {
                questionData = JsonPacketDeserializer.DeserializeQuestionData(responseData);
            }
            else if (responseCode == (byte)enumId.ERROR_MSG)
            {
                string errorMessage = JsonPacketDeserializer.DeserializeErrorResponse(responseData);
                Dispatcher.Invoke(() =>
                {
                    MessageBox.Show(errorMessage, "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                });
                return;
            }
            else
            {
                Dispatcher.Invoke(() =>
                {
                    MessageBox.Show("Unexpected response from server.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                });
                return;
            }

            if (questionData.question != null)
            {
                Question.Text = questionData.question;
                btnAnswer1.Content = questionData.answer1;
                btnAnswer2.Content = questionData.answer2;
                btnAnswer3.Content = questionData.answer3;
                btnAnswer4.Content = questionData.answer4;
            }
        }

        private void FetchNextQuestion()
        {
            if (!answered)
            {
                submitAnswer(0);
            }

            count++;
            if (count == NumOfQuestionsInGame)
            {
                Close();
                double left = this.Left;
                double top = this.Top;

                GameStatsWindow statsWindow = new GameStatsWindow(isPlaying, _menuWindow, top, left);
                statsWindow.Show();
            }
            else
            {
                setQuestions();
                EnableAllButtons();

                btnAnswer1.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#1E90FF"));
                btnAnswer2.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("OrangeRed"));
                btnAnswer3.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("MediumSeaGreen"));
                btnAnswer4.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("Gold"));

                answered = false;
                timeLeft = timePerQuestion;
                timer.Start();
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

        protected override void OnClosed(EventArgs e)
        {
            timer?.Stop();  // Stop the timer if it's running
            timer = null;   // Release the timer
            base.OnClosed(e);
        }

        private void btnAnswer_Click(object sender, RoutedEventArgs e)
        {
            var button = sender as Button;

            if (button != null)
            {
                submitAnswer(int.Parse(button.Name[9].ToString()));
                SetButtonLighterColor(button);
                DisableAllButtons();
                StartDarkMode();
                clickedButton = button;
            }
        }

        private void submitAnswer(int answerId)
        {
            byte[] requestData = JsonPacketSerializer.SerializeSubmitAnswerRequest(answerId, (byte)enumId.SUBMIT_ANSWER_REQ);
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.SUBMIT_ANSWER_RES)
            {
                answered = true;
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

        private void SetButtonLighterColor(Button button)
        {
            switch (button.Name)
            {
                case "btnAnswer1":
                    button.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#87CEFA"));
                    break;
                case "btnAnswer2":
                    button.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#FFA07A"));
                    break;
                case "btnAnswer3":
                    button.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#66CDAA"));
                    break;
                case "btnAnswer4":
                    button.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#FFFACD"));
                    break;
            }
        }

        private void DisableAllButtons()
        {
            btnAnswer1.IsEnabled = false;
            btnAnswer2.IsEnabled = false;
            btnAnswer3.IsEnabled = false;
            btnAnswer4.IsEnabled = false;
        }

        private void EnableAllButtons()
        {
            btnAnswer1.IsEnabled = true;
            btnAnswer2.IsEnabled = true;
            btnAnswer3.IsEnabled = true;
            btnAnswer4.IsEnabled = true;

            if (clickedButton != null)
            {
                SetButtonOriginalColor(clickedButton);
                clickedButton = null;
            }
        }

        private void SetButtonOriginalColor(Button button)
        {
            switch (button.Name)
            {
                case "btnAnswer1":
                    button.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("#1E90FF"));
                    break;
                case "btnAnswer2":
                    button.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("OrangeRed"));
                    break;
                case "btnAnswer3":
                    button.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("MediumSeaGreen"));
                    break;
                case "btnAnswer4":
                    button.Background = new SolidColorBrush((Color)ColorConverter.ConvertFromString("Gold"));
                    break;
            }
        }

        private void StartDarkMode()
        {
            DarkOverlay.Visibility = Visibility.Visible;
        }

        private void EndDarkMode()
        {
            DarkOverlay.Visibility = Visibility.Collapsed;
            EnableAllButtons();
        }
    }
}

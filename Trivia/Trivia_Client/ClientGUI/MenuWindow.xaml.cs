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
using System.Windows.Media.Animation;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace ClientGUI
{
    public partial class MenuWindow : Window
    {
        private bool isPlaying;

        public MenuWindow(bool isPlaying, double top, double left)
        {
            InitializeComponent();
            this.isPlaying = isPlaying;
            this.Loaded += MenuWindow_Loaded;
            this.Top = top;
            this.Left = left;
        }

        private void MenuWindow_Loaded(object sender, RoutedEventArgs e)
        {
            UpdateMusicButton();
        }

        public void changePlayingVar(bool playing)
        {
            this.isPlaying = playing;
        }

        private void Window_Loaded(object sender, RoutedEventArgs e)
        {
            Storyboard buttonsSlideDown = (Storyboard)this.Resources["ButtonsSlideDown"];
            buttonsSlideDown.Begin(); 

            Storyboard logoFadeIn = (Storyboard)this.Resources["LogoFadeIn"];
            logoFadeIn.Begin();

            Storyboard menuTextFadeIn = (Storyboard)this.Resources["MenuTextFadeIn"];
            menuTextFadeIn.Begin();
        }

        public void UpdateMusicButton()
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

        private void btnCreateRoom_Click(object sender, RoutedEventArgs e)
        {
            double left = this.Left;
            double top = this.Top;

            CreateRoomWindow createRoomWindow = new CreateRoomWindow(isPlaying, this, left, top);
            createRoomWindow.Show();
            Hide();
        }

        private void btnJoinRoom_Click(object sender, RoutedEventArgs e)
        {
            double left = this.Left;
            double top = this.Top;

            JoinRoomWindow joinRoomWindow = new JoinRoomWindow(isPlaying, this, left, top);
            joinRoomWindow.Show();
            Hide();
        }

        private void btnStatistics_Click(object sender, RoutedEventArgs e)
        {
            double left = this.Left;
            double top = this.Top;

            StatisticsWindow statisticsWindow = new StatisticsWindow(isPlaying, this, left, top);
            statisticsWindow.Show();
            Hide();
        }

        private void btnUserStatistics_Click(object sender, RoutedEventArgs e)
        {
            double left = this.Left;
            double top = this.Top;

            UserStatsWindow UserStatsWinw = new UserStatsWindow(isPlaying, this, left, top);
            UserStatsWinw.Show();
            Hide();
        }

        private void btnMoreOptions_Click(object sender, RoutedEventArgs e)
        {
            double left = this.Left;
            double top = this.Top;

           MoreOptionsWindow MoreOptionsWin = new MoreOptionsWindow(isPlaying, this, left, top);
            MoreOptionsWin.Show();
            Hide();
        }
    }
}

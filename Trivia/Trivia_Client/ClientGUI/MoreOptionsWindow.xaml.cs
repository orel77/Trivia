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
    public partial class MoreOptionsWindow : Window
    {
        private bool _isPlaying;
        private MenuWindow _menuWindow;

        public MoreOptionsWindow(bool isPlaying, MenuWindow menuWindow, double left, double top)
        {
            InitializeComponent();
            _isPlaying = isPlaying;
            _menuWindow = menuWindow;
            this.Left = left;
            this.Top = top;
            this.Loaded += MoreOptionsWindow_Loaded;
        }

        private void MoreOptionsWindow_Loaded(object sender, RoutedEventArgs e)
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

        private void btnAddQuestions_Click(object sender, RoutedEventArgs e)
        {
            double left = this.Left;
            double top = this.Top;

            AddQuestionsWindow AddQuestionsWin = new AddQuestionsWindow(_isPlaying, _menuWindow, left, top);
            AddQuestionsWin.Show();
            Close();
        }

        private void btn1v1_Click(object sender, RoutedEventArgs e)
        {
            double left = this.Left;
            double top = this.Top;

            Window1v1 Win1v1 = new Window1v1(_isPlaying, _menuWindow, left, top);
            Win1v1.Show();
            Close();
        }

        private void btnReturn_Click(object sender, RoutedEventArgs e)
        {

            _menuWindow.changePlayingVar(_isPlaying);
            _menuWindow.Show();
            Close();
            _menuWindow.UpdateMusicButton();
        }
    }
}

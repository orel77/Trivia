using System.Windows.Shapes;
using System.Windows.Threading;
using System.Windows;
using System;

namespace ClientGUI
{
    public partial class SplashScreen : Window
    {
        readonly DispatcherTimer dispatcherTimer = new DispatcherTimer();

        public SplashScreen()
        {
            InitializeComponent();

            dispatcherTimer.Tick += MySplash; 
            dispatcherTimer.Interval = TimeSpan.FromSeconds(6);
            dispatcherTimer.Start();
        }

        private void MySplash(object? sender, EventArgs e)
        {
            LoginWindow loginW = new LoginWindow();
            loginW.Show();

            dispatcherTimer.Stop();
            Close();
        }
    }
}


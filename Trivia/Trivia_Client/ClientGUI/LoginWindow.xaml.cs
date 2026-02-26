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
using System.Windows.Navigation;
using System.Windows.Shapes;
using System.Windows.Threading;

namespace ClientGUI
{
    public partial class LoginWindow : Window
    {
        private bool isPlaying = true;

        public LoginWindow()
        {
            InitializeComponent();
            var app = (App)Application.Current;
            app.MediaPlayer.Play();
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


        private bool SendLoginRequest(string username, string password)
        {
            byte[] requestData = JsonPacketSerializer.SerializeLoginRequest(username, password, (byte)enumId.LOGIN_REQ); 
            var app = (App)Application.Current;     // Access the SocketManager from the App instance
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.LOGIN_RES)
            {
                int status = JsonPacketDeserializer.DeserializeLoginResponse(responseData); 
                return status == 1; 
            }
            else if (responseCode == (byte)enumId.ERROR_MSG)
            {
                // Deserialize the error response
                string errorMessage = JsonPacketDeserializer.DeserializeErrorResponse(responseData);
                MessageBox.Show(errorMessage, "Login Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
            else
            {
                // Handle unexpected response codes
                MessageBox.Show("Unexpected response from server.", "Login Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }




        private void btnLogin_Click(object sender, RoutedEventArgs e)
        {
            string username = txtUser.Text;
            string password = txtPassword.Password;
            bool loginSuccessful = SendLoginRequest(username, password);

            if (loginSuccessful)
            {
                MenuWindow menuWindow = new MenuWindow(isPlaying, this.Top, this.Left);
                menuWindow.Show();

                Close();
            }
        }


        private void btnRegister_Click(object sender, RoutedEventArgs e)
        {
            RegisterWindow registerW = new RegisterWindow(isPlaying, this.Top, this.Left);
            registerW.Show();

            Close();
        }

        private void btnMusic_Click(object sender, RoutedEventArgs e)
        {
            var app = (App)Application.Current;
            if (isPlaying)
            {
                app.MediaPlayer.Pause();
                ((Image)((Button)sender).Template.FindName("MusicImage", (Button)sender)).Source = new BitmapImage(new Uri("/Images/sound_off.png", UriKind.Relative));
            }
            else
            {
                app.MediaPlayer.Play();
                ((Image)((Button)sender).Template.FindName("MusicImage", (Button)sender)).Source = new BitmapImage(new Uri("/Images/sound_on.png", UriKind.Relative));
            }
            isPlaying = !isPlaying;
        }
    }
}


using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.RegularExpressions;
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
    /// <summary>
    /// Interaction logic for RegisterWindow.xaml
    /// </summary>
    public partial class RegisterWindow : Window
    {
        private bool isPlaying;

        public RegisterWindow(bool isPlaying, double top, double left)
        {
            InitializeComponent();
            this.isPlaying = isPlaying;
            this.Loaded += RegisterWindow_Loaded;
            this.Top = top;
            this.Left = left;
        }

        private void RegisterWindow_Loaded(object sender, RoutedEventArgs e)
        {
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

        private bool SendRegisterRequest(string uName, string pass, string email)
        {
            byte[] requestData = JsonPacketSerializer.SerializeSignupRequest(uName, pass, email, (byte)enumId.SIGNUP_REQ);
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.SIGNUP_RES)
            {
                // Deserialize the login response
                int status = JsonPacketDeserializer.DeserializeLoginResponse(responseData);
                return  status == 1;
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



        private void btnReg_Click(object sender, RoutedEventArgs e)
        {
            string username = txtUser.Text;
            string password = txtPassword.Password;
            string email = txtEmail.Text;
            string street = txtStreet.Text;
            string apt = txtApt.Text;
            string city = txtCity.Text;
            string phone = txtPhone.Text;
            string dob = txtDOB.Text;

            if (!ValidateInput(username, password, email, street, apt, city, phone, dob))
            {
                return;
            }

            bool loginSuccessful = SendRegisterRequest(username, password, email);

            if (loginSuccessful)
            {
                MenuWindow menuWindow = new MenuWindow(isPlaying, this.Top, this.Left);
                menuWindow.Show();

                Close();
            }
        }

        private bool ValidateInput(string username, string password, string email, string street, string apt, string city, string phone, string dob)
        {
            var emailRegex = new Regex(@"^[A-Za-z0-9]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$");
            var passwordRegex = new Regex(@"^(?=.*[A-Z])(?=.*[a-z])(?=.*\d)(?=.*[*&^%$#@!]).{8,}$");
            var streetRegex = new Regex(@"^[A-Za-z\s]+$");
            var aptRegex = new Regex(@"^\d+$");
            var cityRegex = new Regex(@"^[A-Za-z\s]+$");
            var phoneRegex = new Regex(@"^0\d{1,2}\d{7}$");
            var dobRegex = new Regex(@"^\d{2}(\.|\/)\d{2}(\.|\/)\d{4}$");

            if (!emailRegex.IsMatch(email))
            {
                MessageBox.Show("Invalid email format.", "Validation Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
            if (!passwordRegex.IsMatch(password))
            {
                MessageBox.Show("Password must be at least 8 characters long and contain uppercase letters, lowercase letters, digits, and special characters (*&^%$#@!).", "Validation Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
            if (!streetRegex.IsMatch(street))
            {
                MessageBox.Show("Street must start with Capital letter and contain only letters!", "Validation Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
            if(!aptRegex.IsMatch(apt))
            {
                MessageBox.Show("Apt must be a number", "Validation Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
            if (!cityRegex.IsMatch(city))
            {
                MessageBox.Show("City must start with Capital letter and contain only letters!", "Validation Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
            if (!phoneRegex.IsMatch(phone))
            {
                MessageBox.Show("Phone number must start with 0 and be in the format of two digits for city (e.g. 02) or three digits for cell phone (e.g. 050) followed by 7 digits.", "Validation Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
            if (!dobRegex.IsMatch(dob))
            {
                MessageBox.Show("Date of birth must be in the format DD.MM.YYYY or DD/MM/YYYY.", "Validation Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }

            return true;
        }
    }
}

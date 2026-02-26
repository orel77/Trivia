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
    /// <summary>
    /// Interaction logic for CreateRoomWindow.xaml
    /// </summary>
    public partial class CreateRoomWindow : Window
    {
        private bool isPlaying;
        private MenuWindow _menuWindow;


        public CreateRoomWindow(bool isPlaying, MenuWindow menuWindow, double left, double top)
        {
            InitializeComponent();
            this.isPlaying = isPlaying;
            _menuWindow = menuWindow;
             Loaded += CreateRoomWindow_Loaded;
            this.Left = left;
            this.Top = top;
        }

        private void CreateRoomWindow_Loaded(object sender, RoutedEventArgs e)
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

        private bool sandRequestToServer(string roomName, int roomSize, int questionsCount, int timer)
        {
            if (Char.IsDigit(roomName[0]) || roomName.Contains(" "))
            {
                MessageBox.Show("Room name is Illigal.", "Creating Room Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }

            byte[] requestData = JsonPacketSerializer.SerializeCreateRoomRequest(roomName, roomSize, questionsCount, timer, (byte)enumId.CREATE_ROOM_REQ);  
            var app = (App)Application.Current;  
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.CREATE_ROOM_RES)
            {
                int status = JsonPacketDeserializer.DeserializeCreateRoomResponse(responseData); 
                return status == 1;
            }
            else if (responseCode == (byte)enumId.ERROR_MSG)
            {
                string errorMessage = JsonPacketDeserializer.DeserializeErrorResponse(responseData);
                MessageBox.Show(errorMessage, "Creating Room Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
            else
            {
                MessageBox.Show("Unexpected response from server.", "Creating Room Error", MessageBoxButton.OK, MessageBoxImage.Error);
                return false;
            }
        }


        private void CreateRoom_Click(object sender, RoutedEventArgs e)
        {
            if(sandRequestToServer(txtRoomName.Text, int.Parse(roomSize.Text), int.Parse(questionsNum.Text), int.Parse(timePerQuestion.Text)))
            {
                MessageBox.Show("Created room successfully!");
                WaitingWindow waitingWindow = new WaitingWindow(isPlaying, _menuWindow, Left, Top, txtRoomName.Text, true, int.Parse(questionsNum.Text), int.Parse(timePerQuestion.Text));
                waitingWindow.Show();
                Close();
            }
        }
    }
}

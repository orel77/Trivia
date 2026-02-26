using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Timers;
using Newtonsoft.Json.Linq;
using static ClientGUI.JsonPacketDeserializer;
using System.Threading.Tasks;
using System.Windows.Input;

namespace ClientGUI
{
    public partial class JoinRoomWindow : Window
    {
        private bool isPlaying;
        private MenuWindow _menuWindow;
        private Timer timer;
        private bool isMessageBoxShown = false;
        private List<RoomData> roomDatas;

        public JoinRoomWindow(bool isPlaying, MenuWindow menuWindow, double left, double top)
        {
            InitializeComponent();
            this.isPlaying = isPlaying;
            _menuWindow = menuWindow;

            Loaded += JoinRoomWindow_Loaded;
            this.Left = left;
            this.Top = top;

            timer = new Timer();
            timer.Interval = 3000; // Request rooms every 3 seconds
            timer.Elapsed += Timer_Elapsed;
            timer.Start();
        }

        private void JoinRoomWindow_Loaded(object sender, RoutedEventArgs e)
        {
            UpdateMusicButton();
            RequestRooms();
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

        private void Timer_Elapsed(object sender, ElapsedEventArgs e)
        {
            RequestRooms();
        }

        private async void RequestRooms()
        {
            try
            {
                List<RoomData> rooms = await Task.Run(() => RequestRoomsFromServer());
                roomDatas = rooms;
                Dispatcher.Invoke(() =>
                {
                    UpdateRoomsUI(rooms);
                });
            }
            catch (Exception ex)
            {
                Dispatcher.Invoke(() =>
                {
                    MessageBox.Show($"Failed to request rooms: {ex.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                });
            }
        }

        private List<RoomData> RequestRoomsFromServer()
        {
            byte[] requestData = { (byte)enumId.GET_ROOMS_REQ };
            var app = (App)Application.Current;
            app.SocketManager.SendData(requestData);
            byte[] responseData = app.SocketManager.ReceiveData();
            byte responseCode = responseData[0];

            if (responseCode == (byte)enumId.GET_ROOMS_RES)
            {
                return JsonPacketDeserializer.DeserializeGetRoomsResponse(responseData);
            }
            else if (responseCode == (byte)enumId.ERROR_MSG)
            {
                string errorMessage = JsonPacketDeserializer.DeserializeErrorResponse(responseData);
                Dispatcher.Invoke(() =>
                {
                    if (!isMessageBoxShown) // prevent spam
                    {
                        MessageBox.Show(errorMessage, "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                        isMessageBoxShown = true;
                    }
                });
                return new List<RoomData>();
            }
            else
            {
                Dispatcher.Invoke(() =>
                {
                    if (!isMessageBoxShown) // prevent spam
                    {
                        MessageBox.Show("Unexpected response from server.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                        isMessageBoxShown = true;
                    }
                });
                return new List<RoomData>();
            }
        }

        private int RequestPlayersInRoomFromServer(int roomId)
        {
            try
            {
                byte[] requestData = JsonPacketSerializer.SerializeGetPlayersInRoomRequest(roomId, (byte)enumId.GET_ROOM_PLAYERS_REQ);
                var app = (App)Application.Current;
                app.SocketManager.SendData(requestData);
                byte[] responseData = app.SocketManager.ReceiveData();
                byte responseCode = responseData[0];

                if (responseCode == (byte)enumId.GET_ROOM_PLAYERS_RES)
                {
                    isMessageBoxShown = false;
                    return JsonPacketDeserializer.DeserializeGetPlayersInRoomResponse(responseData).Split(',').Length;
                }
                else if (responseCode == (byte)enumId.ERROR_MSG)
                {
                    string errorMessage = JsonPacketDeserializer.DeserializeErrorResponse(responseData);
                    Dispatcher.Invoke(() =>
                    {
                        if (!isMessageBoxShown) // prevent spam
                        {
                            MessageBox.Show(errorMessage, "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                            isMessageBoxShown = true;
                        }
                    });
                    return 0;
                }
                else
                {
                    Dispatcher.Invoke(() =>
                    {
                        if (!isMessageBoxShown) // prevent spam
                        {
                            MessageBox.Show("Unexpected response from server.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                            isMessageBoxShown = true;
                        }
                    });
                    return 0;
                }
            }
            catch (Exception ex)
            {
                Dispatcher.Invoke(() =>
                {
                    MessageBox.Show($"Failed to request players in room: {ex.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                });
                return 0;
            }
        }

        private void UpdateRoomsUI(List<RoomData> rooms)
        {
            roomsStackPanel.Children.Clear(); // Clear previous UI elements before updating

            if (rooms.Count == 0)
            {
                noRoomsMessage.Visibility = Visibility.Visible;
            }
            else
            {
                noRoomsMessage.Visibility = Visibility.Collapsed;

                foreach (var room in rooms)
                {
                    Border border = new Border
                    {
                        Background = new SolidColorBrush(Colors.LightBlue),
                        Margin = new Thickness(5)
                    };

                    Grid grid = new Grid();
                    grid.ColumnDefinitions.Add(new ColumnDefinition());
                    grid.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(60) });
                    grid.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(10) });
                    grid.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(200) });

                    TextBlock roomNameBlock = new TextBlock
                    {
                        Text = room.RoomName,
                        Foreground = new SolidColorBrush(Colors.Black),
                        FontSize = 14,
                        FontWeight = FontWeights.Bold,
                        FontFamily = new FontFamily("Montserrat"),
                        VerticalAlignment = VerticalAlignment.Center,
                        HorizontalAlignment = HorizontalAlignment.Left,
                        Margin = new Thickness(10, 0, 0, 0)
                    };
                    grid.Children.Add(roomNameBlock);
                    Grid.SetColumn(roomNameBlock, 0);

                    TextBlock roomCapacityBlock = new TextBlock
                    {
                        Text = $"{RequestPlayersInRoomFromServer(room.Id)}/{room.Max}",
                        Foreground = new SolidColorBrush(Colors.Black),
                        FontSize = 14,
                        FontWeight = FontWeights.Bold,
                        FontFamily = new FontFamily("Montserrat"),
                        VerticalAlignment = VerticalAlignment.Center,
                        HorizontalAlignment = HorizontalAlignment.Left,
                        Margin = new Thickness(10, 0, 0, 0)
                    };
                    grid.Children.Add(roomCapacityBlock);
                    Grid.SetColumn(roomCapacityBlock, 1);

                    Button joinButton = new Button
                    {
                        Content = "Join",
                        Name = room.RoomName,
                        Background = new SolidColorBrush(Color.FromRgb(128, 23, 151)),
                        Foreground = new SolidColorBrush(Colors.White),
                        FontFamily = new FontFamily("Montserrat"),
                        FontSize = 14,
                        VerticalAlignment = VerticalAlignment.Center,
                        HorizontalAlignment = HorizontalAlignment.Center,
                        Width = 50,
                        Margin = new Thickness(0, 5, 0, 5)
                    };
                    joinButton.Click += (s, e) => JoinRoom(room.Id, room.RoomName);
                    grid.Children.Add(joinButton);
                    Grid.SetColumn(joinButton, 3);

                    border.Child = grid;
                    roomsStackPanel.Children.Add(border);
                }
            }
        }

        private async void JoinRoom(int roomId, string roomName)
        {
            try
            {
                byte[] requestData = JsonPacketSerializer.SerializeJoinRoomRequest(roomId, (byte)enumId.JOIN_ROOM_REQ);
                var app = (App)Application.Current;
                app.SocketManager.SendData(requestData);
                byte[] responseData = app.SocketManager.ReceiveData();
                byte responseCode = responseData[0];

                if (responseCode == (byte)enumId.JOIN_ROOM_RES)
                {
                    int status = JsonPacketDeserializer.DeserializeJoinRoomResponse(responseData);
                    if (status == 1)
                    {
                        int index = 0;
                        foreach (var room in roomDatas)
                        {
                            if (room.Id == roomId)
                            {
                                break;
                            }
                            else
                            {
                                index++;
                            }
                        }

                        WaitingWindow waitingWindow = new WaitingWindow(isPlaying, _menuWindow, Left, Top, roomName, false, roomDatas[index].NumOfQuestionsInGame, roomDatas[index].TimePerQuestion);
                        waitingWindow.Show();
                        Close();
                        MessageBox.Show("Joined room successfully!");
                    }
                    else
                    {
                        MessageBox.Show("Failed to join the room.");
                    }
                }
                else if (responseCode == (byte)enumId.ERROR_MSG)
                {
                    string errorMessage = JsonPacketDeserializer.DeserializeErrorResponse(responseData);
                    MessageBox.Show(errorMessage, "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                }
                else
                {
                    MessageBox.Show("Unexpected response from server.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show($"Failed to join room: {ex.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        protected override void OnClosing(System.ComponentModel.CancelEventArgs e)
        {
            base.OnClosing(e);
            timer.Stop();
            timer.Dispose();
        }
    }
}

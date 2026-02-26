using System;
using System.Windows;
using System.Windows.Media;

namespace ClientGUI
{
    public partial class App : Application
    {
        private MediaPlayer mediaPlayer;
        private ClientSocketManager socketManager;

        protected override void OnStartup(StartupEventArgs e)
        {
            base.OnStartup(e);

            socketManager = new ClientSocketManager();
            socketManager.ConnectToServer();

            mediaPlayer = new MediaPlayer();
            MediaPlayer.Open(new Uri("music/bosa.mp3", UriKind.Relative));
            MediaPlayer.MediaEnded += (sender, args) =>
            {
                MediaPlayer.Position = TimeSpan.Zero;
            };

            MediaPlayer.MediaEnded += (sender, args) =>
            {
                MediaPlayer.Open(new Uri("music/8_BIT.mp3", UriKind.Relative));       
            };

        }

        public ClientSocketManager SocketManager
        {
            get { return socketManager; }
        }

        public MediaPlayer MediaPlayer
        {
            get { return mediaPlayer; }
        }

        protected override void OnExit(ExitEventArgs e)
        {
            base.OnExit(e);
            socketManager.DisconnectFromServer();
            mediaPlayer.Stop();
            mediaPlayer.Close();
        }
    }
}

using System;
using System.Net.Sockets;
using System.Threading;
using System.Threading.Tasks;

namespace ClientGUI
{
    public class ClientSocketManager
    {
        private const string ServerAddress = "127.0.0.1";
        private const int Port = 8060;
        private const int RetryInterval = 2000; // 2 seconds waiting before retrying to reconect if unsecceded
        private const int First_Five_Bytes = 5;
        private Socket clientSocket;
        private CancellationTokenSource cancellationTokenSource;

        public ClientSocketManager()
        {
            cancellationTokenSource = new CancellationTokenSource();
        }

        public void ConnectToServer()
        {
            Task.Run(() => AttemptConnection(cancellationTokenSource.Token));
        }

        private async Task AttemptConnection(CancellationToken cancellationToken)
        {
            while (!cancellationToken.IsCancellationRequested)
            {
                try
                {
                    clientSocket = new Socket(AddressFamily.InterNetwork, SocketType.Stream, ProtocolType.Tcp);
                    await Task.Factory.FromAsync(
                        clientSocket.BeginConnect(ServerAddress, Port, null, null),
                        clientSocket.EndConnect);
                    Console.WriteLine("Connected to server successfully.");
                    break; // Exit the loop if connection is successful.
                }
                catch (Exception ex)
                {
                    Console.WriteLine("Error connecting to server: " + ex.Message);
                    await Task.Delay(RetryInterval, cancellationToken); // Wait before retrying.
                }
            }
        }


        public void SendData(byte[] data)
        {
            try
            {
                clientSocket.Send(data);
            }
            catch (Exception ex)
            {
                Console.WriteLine("Error sending data: " + ex.Message);
            }
        }


        public byte[] ReceiveData()
        {
            try
            {
                byte[] initialBuffer = new byte[First_Five_Bytes];// Buffer to receive the first 5 bytes (1 byte code + 4 bytes length)
                int bytesRead = clientSocket.Receive(initialBuffer, 0, First_Five_Bytes, SocketFlags.None);
                if (bytesRead != First_Five_Bytes)
                {
                    throw new Exception("Failed to receive the initial 5 bytes.");
                }

                int length = (initialBuffer[1] << 24) | (initialBuffer[2] << 16) | (initialBuffer[3] << 8) | initialBuffer[4];
                byte[] receivedData = new byte[length];

                int totalBytesRead = 0;
                while (totalBytesRead < length)
                {
                    bytesRead = clientSocket.Receive(receivedData, totalBytesRead, length - totalBytesRead, SocketFlags.None);
                    if (bytesRead <= 0)
                    {
                         throw new Exception("Error receiving data from server.");
                    }
                    totalBytesRead += bytesRead;
                }

                // Concatenate the initial buffer and the received data
                byte[] data = new byte[First_Five_Bytes + length];
                Buffer.BlockCopy(initialBuffer, 0, data, 0, First_Five_Bytes);
                Buffer.BlockCopy(receivedData, 0, data, First_Five_Bytes, length);

                return data;
            }
            catch (Exception ex)
            {
                Console.WriteLine("Error receiving data: " + ex.Message);
                return null;
            }
        }


        public void DisconnectFromServer()
        {
            cancellationTokenSource.Cancel();
            try
            {
                if (clientSocket.Connected)
                {
                    clientSocket.Shutdown(SocketShutdown.Both);
                    clientSocket.Close();
                }
            }
            catch (Exception ex)
            {
                Console.WriteLine("Error disconnecting from server: " + ex.Message);
            }
        }
    }
}

#include<iostream>
#include<vector>
#include<unordered_map>
#include<utility>
#include<queue>
#include<unordered_set>
#include<stack>
#include<climits>
#include<fstream>
using namespace std;

vector<string> cities;
unordered_map<string, vector<pair<string, int>>> routes;

int main(){

    int choice;
    cout<<"==============================="<<endl;
    cout<<"SMART ROUTE FINDER"<<endl;
    cout<<"==============================="<<endl;

    do{
        cout<<endl;
        cout<<"1. Add City"<<endl;
        cout<<"2. Display Cities"<<endl;
        cout<<"3. Delete City"<<endl;
        cout<<"4. Search City"<<endl;
        cout<<"5. Add Route "<<endl;
        cout<<"6. Display Routes"<<endl;
        cout<<"7. BFS Traversal"<<endl;
        cout<<"8. DFS Traversal"<<endl;
        cout<<"9. Shortest Path"<<endl;
        cout<<"10.Save Cities"<<endl;
        cout<<"11.Graph Statistics"<<endl;
        cout<<"12.Exit"<<endl;

        cout<<endl;
        cout<<"Enter your choice: ";
        cin>>choice;
        cout<<endl;


        switch(choice){

            case 1:
            {
                string city_name;
                bool found = false;

                cout<<"Enter city name:" ;
                cin>>city_name;

                for(int i=0;i<cities.size();i++){
                    if(cities[i] == city_name){
                        found = true;
                        break;
                    }
                }

                if(found){
                    cout<<"City already exists"<<endl;
                }
                else{
                    cities.push_back(city_name);
                    cout<<"City added successfully"<<endl;
                }
                break;
            }



            case 2:
            {
                if(cities.empty()){
                    cout<<"no cities available"<<endl;
                }
                else{
                    cout<<"Cities are:"<<endl;
                    for(int i=0;i<cities.size();i++){
                        cout<<i+1<<" "<<cities[i]<<endl;
                    }
                }
                break;
            }
            


            case 3:
            {
                string city_name;
                bool found = false;

                cout<<"Enter city name to delete: ";
                cin>>city_name;

                for(int i=0;i<cities.size();i++){
                    if(cities[i] == city_name){
                    cities.erase(cities.begin() + i);
                    found = true;
                    break;
                    }
                }

                if(!found){
                    cout<<"City not found"<<endl;
                
                break;
                }

                routes.erase(city_name);

               for(auto & city : routes){

                for(int i=0;i<city.second.size();i++){

                    if(city.second[i].first == city_name){

                        city.second.erase(city.second.begin() + i);
                        i--;
                        
                    }
                }
               }
               cout << "City and all connected routes deleted successfully." << endl;
               break;
            }
            



            case 4:
            {
                string city_name;
                bool found = false;

                cout<<"Enter city name to search: ";
                cin>>city_name;

                for(int i=0;i<cities.size();i++){
                    if(cities[i] == city_name){
                        found = true;
                        cout<<"City found at position: "<<i+1<<endl;
                        break;
                    }
                }
                if(!found){
                    cout<<"City not found "<<endl;
                    
                }
                break;
            }
           



            case 5:
            {
                string source, destination;
                int distance;

                bool source_found = false;
                bool dest_found = false;

                cout<<"Enter source city: ";
                cin>>source;

                cout<<"Enter destination city: ";
                cin>>destination;

                cout<<"Enter distance: ";
                cin>>distance;

                if(distance <= 0)
                    {
                 cout << "Distance must be greater than 0." << endl;
                   break;
                }

                if(source == destination){
                    cout<<"source and destination cannot be same!"<<endl;
                    break;
                }

                for(int i=0;i<cities.size();i++){
                    if(cities[i] == source){
                        source_found = true;
                        break;
                    }
                }

                for(int i=0;i<cities.size();i++){
                    if(cities[i] == destination){
                        dest_found = true;
                         break;
                    } 
                    
                }

                if(!source_found || !dest_found){

                    if(!source_found){
                    cout<<"Source city not found"<<endl;

                }
                
                    if(!dest_found){
                    cout<<"Destination city not found"<<endl;
                }
            }



                else
                   {
    bool routeExists = false;

    for(int i = 0; i < routes[source].size(); i++)
    {
        if(routes[source][i].first == destination)
        {
            routeExists = true;
            
        }
        break;
    }

          if(routeExists)
           {
        cout << "Route already exists!" << endl;
    }
           else
              {
        routes[source].push_back({destination, distance});
        routes[destination].push_back({source, distance});

        cout << "Route added successfully." << endl;
    }
   }
   break;
            }



            case 6:
            {
                if(routes.empty()){
                    cout<<"No routes available"<<endl;
                    break;
                }

                cout<<"\n ====== Routes map ======"<<endl;

                for(const auto& city : routes ){
                    cout<<"\n "<<city.first<<endl;

                    for(int i=0;i<city.second.size();i++){
                        cout<<" -> "<<city.second[i].first<<" ( "<<city.second[i].second <<" KM )"<<endl;
                    }
                }
                break;  
            }


            case 7:
            {
                string start_city;

                cout<<"Enter starting city: ";
                cin>>start_city;

                bool found = false;

                for(int i=0;i<cities.size();i++){
                    if(cities[i] == start_city){
                        found = true;
                        break;
                    }
                }
                if(!found){
                    cout<<"City not found"<<endl;
                    break;
                }

                queue<string> q;
                unordered_set<string> visited;

                q.push(start_city);
                visited.insert(start_city);

                cout<<"\n BFS Traversal: \n";

                while(!q.empty()){
                    string current_city = q.front();
                    q.pop();
                    cout<<current_city<<" ";

                    for(int i=0;i<routes[current_city].size();i++){
                        string neighbour = routes[current_city][i].first;

                        if(visited.find(neighbour) == visited.end()){
                            visited.insert(neighbour);
                            q.push(neighbour);
                        }
                    }
                }
                cout<<endl;

                break;
                
            }




            case 8:
             {
    string start_city;

    cout << "Enter Starting City: ";
    cin >> start_city;

    bool found = false;

    for(int i = 0; i < cities.size(); i++)
    {
        if(cities[i] == start_city)
        {
            found = true;
            break;
        }
    }

    if(!found)
    {
        cout << "City Not Found!" << endl;
        break;
    }

    stack<string> st;
    unordered_set<string> visited;

    st.push(start_city);

    cout << "\nDFS Traversal:\n";

    while(!st.empty())
    {
        string current = st.top();
        st.pop();

        if(visited.find(current) != visited.end())
        {
            continue;
        }

        visited.insert(current);

        cout << current << " ";

        for(int i = routes[current].size() - 1; i >= 0; i--)
        {
            string neighbour = routes[current][i].first;

            if(visited.find(neighbour) == visited.end())
            {
                st.push(neighbour);
            }
        }
    }

    cout << endl;

    break;
}
           



            case 9:
            {
                string source, destination;

                cout<<"Enter source city: ";
                cin>>source;

                cout<<"Enter destination city: ";
                cin>>destination;


                bool sourceFound = false;
                bool destinationFound = false;

                for(int i = 0; i < cities.size(); i++)
                      {
                        if(cities[i] == source)
                               {
                                  sourceFound = true;
                          }

                       if(cities[i] == destination)
                              {
                            destinationFound = true;
                            }
                    }

                    if(!sourceFound || !destinationFound)
                           {
                        cout << "Invalid source or destination city!" << endl;
                            break;
                        }


                unordered_map<string, int> dist;
                unordered_set<string> visited;
                unordered_map<string, string> parent;

                for(int i=0;i<cities.size();i++){
                    dist[cities[i]] = INT_MAX;
                }
                dist[source] = 0;

                for(int count = 0; count < cities.size();count++){
                    string current = "";
                    int mini = INT_MAX;


                    for(int i = 0; i< cities.size(); i++){
                        if(!visited.count(cities[i]) && dist[cities[i]] < mini){
                            mini = dist[cities[i]];
                            current = cities[i];
                        }
                    }

                    if(current == "")
                        break;
                    
                    visited.insert(current);


                     for(int i = 0; i < routes[current].size(); i++)
        {
            string neighbour = routes[current][i].first;
            int weight = routes[current][i].second;

            if(!visited.count(neighbour))
            {
               if(dist[current] != INT_MAX &&
                    dist[current] + weight < dist[neighbour])
                      {
                       dist[neighbour] = dist[current] + weight;
                         parent[neighbour] = current;
                      }
            }
        }
    }

    if(dist[destination] == INT_MAX)
    {
        cout << "No Path Exists!" << endl;
    }

    else
      {
    vector<string> path;

    string current = destination;

    while(current != source)
    {
        path.push_back(current);
        current = parent[current];
    }

    path.push_back(source);

    cout << "\nShortest Path:\n";

    for(int i = path.size() - 1; i >= 0; i--)
    {
        cout << path[i];

        if(i != 0)
        {
            cout << " -> ";
        }
    }

    cout << endl;

    cout << "\nShortest Distance = "
         << dist[destination]
         << " KM" << endl;
}

    break;
}

                
             case 10:
                {
    ofstream fout("data.txt");

    // Save Cities
    fout << cities.size() << endl;

    for(int i = 0; i < cities.size(); i++)
    {
        fout << cities[i] << endl;
    }

    // Save Routes
    int totalRoutes = 0;

    for(const auto &city : routes)
    {
        totalRoutes += city.second.size();
    }

    fout << totalRoutes / 2 << endl;

    unordered_set<string> saved;

    for(const auto &city : routes)
    {
        string source = city.first;

        for(int i = 0; i < city.second.size(); i++)
        {
            string destination = city.second[i].first;
            int distance = city.second[i].second;

            string route1 = source + "-" + destination;
            string route2 = destination + "-" + source;

            if(saved.find(route1) == saved.end() &&
               saved.find(route2) == saved.end())
            {
                fout << source << " "
                     << destination << " "
                     << distance << endl;

                saved.insert(route1);
            }
        }
    }

    fout.close();

    cout << "Cities and Routes saved successfully." << endl;

    break;
}
      




          case 11:
            {
    cout << "\n========== GRAPH STATISTICS ==========\n";

    cout << "Total Cities : " << cities.size() << endl;

    int totalRoutes = 0;

    for(const auto &city : routes)
    {
        totalRoutes += city.second.size();
    }

    cout << "Total Routes : " << totalRoutes / 2 << endl;

    if(cities.empty())
    {
        cout << "Graph is Empty!" << endl;
    }
    else
    {
        int maxRoutes = 0;
        string busiestCity;

        for(const auto &city : routes)
        {
            if(city.second.size() > maxRoutes)
            {
                maxRoutes = city.second.size();
                busiestCity = city.first;
            }
        }

        cout << "Most Connected City : " << busiestCity << endl;
        cout << "Connections : " << maxRoutes << endl;
    }

    cout << "======================================\n";

    break;
}
            
         case 12:
{
    cout << "===================================" << endl;
    cout << "Thank You for using Smart Route Finder!" << endl;
    cout << "===================================" << endl;
    break;
}

            default:
            cout<<"Invalid Choice -- Please Enter valid choice"<<endl;

        }

    }
        while(choice != 12);
        return 0;



}
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "router.h"
#include "blog.h"

//implement parse_request_line function
void parse_request_line(char *request,char *method,char *path){
	sscanf(request,"%s %s", method, path);
}

//implement route_request function
void route_request(char *path,char *response){
	char html[10000];

	if (strcmp(path, "/") == 0){
		sprintf(response,
				"HTTP/1.1 200 OK\r\n"
				"Content-Type: text/html\r\n"
				"\r\n"
				"<html>"
				"<head><title> My blog - Home</title></head>"
				"<body>"
				"<h1>Welcome to My Blog!!</h1>"
				"<p>Built with pure C - no libraries!</p>"
				"<ul>"
				"<li><a href='/'>Home</a></li>"
				"<li><a href='/about'>About</a></li>"
				"<li><a href='/contact'>Contact</a></li>"
				"</ul>"
				"</body>"
				"</html>"
		      );
	}else if (strcmp(path, "/about") == 0){
		sprintf(response,
                                "HTTP/1.1 200 OK\r\n"
                                "Content-Type: text/html\r\n"
                                "\r\n"
                                "<html>"
                                "<head><title> My blog - About</title></head>"
                                "<body>"
                                "<h1>Welcome to My Blog!!</h1>"
                                "<p>Welcome to my blog! This website is being served by a <strong>custom-built web server</strong> written entirely in <strong>C</strong>. I built this from the ground up using low-level socket programming to understand how the internet truly works, one byte at a time. No frameworks, no external libraries—just pure code.</p>"
                                "<ul>"
                                "<li><a href='/'>Home</a></li>"
                                "<li><a href='/contact'>Contact</a></li>"
                                "</ul>"
                                "</body>"
                                "</html>"
		      );
	}else if(strcmp(path, "/contact") == 0){
		sprintf(response,
				"HTTP/1.1 200 OK\r\n"
        			"Content-Type: text/html\r\n"
				"\r\n"
        			"<html>"
			        "<head><title>My Blog - Contact</title></head>"
			        "<body>"
			        "<h1>Welcome to My Blog - Contact!</h1>"
			        "<p>Have a question about how this server works? You can reach me at <strong>admin@mycblog.com</strong>. Since I built this entire routing system myself in <strong>C</strong>, I'm always looking for feedback on how to make the socket handling more efficient or the code cleaner!</p>"
			        "<ul>"
			        "<li><a href='/'>Home</a></li>"
			        "<li><a href='/about'>About</a></li>"
			        "</ul>"
			        "</body>"
        			"</html>"
		       );
	}else if(strcmp(path, "/blog") == 0){
		generate_blog_list_html(html);
		sprintf(response,
				"HTTP/1.1 200 OK\r\n"
				"Content-Type: text/html\r\n"
				"\r\n"
				"%s",html
		       );
	}else if(strncmp(path, "/blog/",6) == 0){
		int id = atoi(path + 6);
		if (generate_blog_post_html(id, html)){
			sprintf(response,
					"HTTP/1.1 200 OK\r\n"
					"Content-Type: text/html\r\n"
					"\r\n"
					"%s",html
			       );
		}else{
			sprintf(response,
					"HTTP/1.1 404 Not Found\r\n"
					"Content-Type: text/html\r\n"
					"\r\n"
					"<html><body>"
					"<h1>Post Not Found</h1>"
					"<p>Blog post #%d does not exist.</p>"
					"<a href='blog'>Back to Blog</a>"
					"</body></html>",
					id
					);
		}
	}else{
		sprintf(response,
				"HTTP/1.yyp1 404 Not Found\r\n"
				"Content-Type: text/html\r\n"
				"\r\n"
				"<html>"
				"<head><title>404 - Not Found</title></head>"
				"<body>"
				"<h1>404 - Page Not Found</h1>"
				"<p>The page '%s' does not exist.</p>"
				"<a href='/'> Go to Homepage</a>"
				"</body>"
				"</html>",
				path
		       );
	}
}

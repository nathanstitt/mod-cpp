

drop sequence users_id_seq;
drop table users;
create table users (
	id serial primary key,
	disabled boolean,
	login text not null,
	password text not null,
	company text null,
	last_pageview timestamp,
	created_on timestamp not null default now()
);

create unique index users_index1 on users(login);
create index users_index2 on users(login,disabled);


drop sequence groups_id_seq;
drop table groups;
create table groups (
	id serial primary key,
	name text not null,
	admin integer references users(id)
);
create unique index groups_index1 on groups(name);
create index groups_index2 on groups(admin);

drop table user_group_map;
create table user_group_map (
	user_id integer references users(id)
		on delete cascade
		on update cascade,
	group_id integer references groups(id)
		on delete cascade
		on update cascade
);

create unique index user_group_map_index1 on user_group_map(user_id,group_id);
create index user_group_map_index2 on user_group_map(user_id);
create index user_group_map_index3 on user_group_map(group_id);

drop table group_tree;
create table group_tree(
	group_id integer references groups(id)
		on delete cascade
		on update cascade,
	parent integer references groups(id)
		on delete cascade
		on update cascade
);



drop sequence permissions_id_seq;
drop table permissions;
create table permissions (
	id serial primary key,
	name text not null
);

create index permissions_index1 on permissions(name);

drop table permission_tree;
create table permission_tree(
	permission_id integer references permissions(id)
		on delete cascade
		on update cascade,
	parent integer references permissions(id)
		on delete cascade
		on update cascade
);


drop table group_perm_map;
create table group_perm_map (
	permission_id integer references permissions(id)
		on delete cascade
		on update cascade,
	group_id integer references groups(id)
		on delete cascade
		on update cascade
);

create unique index group_perm_map_index1 on group_perm_map( permission_id,group_id );
create index group_perm_map_index2 on group_perm_map( permission_id );
create index group_perm_map_index3 on group_perm_map( group_id );



insert into users( login,password ) values ( 'nas','' ); -- 1
insert into groups(name,admin) values ( 'admins',currval('users_id_seq') );
insert into group_tree( group_id,parent ) values ( currval('groups_id_seq'),currval('groups_id_seq') );
insert into user_group_map( user_id,group_id ) values ( currval('groups_id_seq'),currval('users_id_seq') ); 


insert into users( login,password ) values ( 'holiday','' ); -- 2
insert into groups(name,admin) values ( 'customers',currval('users_id_seq') );
insert into group_tree( group_id,parent ) values ( currval('groups_id_seq'), 1 );
insert into user_group_map( user_id,group_id ) values ( currval('groups_id_seq'),currval('users_id_seq') ); 

insert into users( login,password ) values ( 'airev','' ); -- 3
insert into groups(name,admin) values ( 'airev',currval('users_id_seq') );
insert into group_tree( group_id,parent ) values ( currval('groups_id_seq'), 1 );
insert into user_group_map( user_id,group_id ) values ( currval('groups_id_seq'),currval('users_id_seq') ); 

insert into users( login,password ) values ( 'guest','' ); -- 4
insert into groups(name,admin) values ( 'guest',currval('users_id_seq') );
insert into group_tree( group_id,parent ) values ( currval('groups_id_seq'),1 );


insert into permissions(name) values ( 'root' ); -- 1
insert into permission_tree( permission_id,parent ) values ( currval('permissions_id_seq'),1 );
insert into group_perm_map( permission_id,group_id ) values ( currval('permissions_id_seq'), ( select id from groups where name='admins' ) );

insert into permissions(name) values ( 'items' ); -- 2
insert into permission_tree( permission_id,parent ) values ( currval('permissions_id_seq'),1);


insert into permissions(name) values ( 'categories' ); -- 3
insert into permission_tree( permission_id,parent ) values ( currval('permissions_id_seq'),1 );
insert into group_perm_map( permission_id,group_id ) values ( currval('permissions_id_seq'), ( select id from groups where name='airev' ) );


--insert into permissions(name) values ( 'users' );
--insert into permission_tree( permission_id,parent ) values ( currval('permissions_id_seq'),currval('permissions_id_seq') - 4 );


\i catalog.sql
#include <iostream>
#include <vector>
#include <cstdlib>
#include <time.h>
#include <map>
#include <cassert>
#include <set>
#include <deque>
#include <algorithm>


public final class Gameobject 
{
   UniqueId gid;
   public ArrayList<ColliderComponent> colliders;
   private boolean localEnabled;
   private boolean globalEnabled;
   private boolean toDestroyed;
   private boolean destroyed;
   Map<Class<?>, List<Component>> components;
   public EventManager eventManager;
   private Gameobject parent;
   ArrayList<Gameobject> children;
   Game game;

   public:
   Gameobjec t(Game game) 
   {
      this(game, (Gameobject)null, true, false);
   }

   public:
   Gameobjec t(Game game, boolean enabled) 
   {
      this(game, (Gameobject)null, enabled, false);
   }

   public:
   Gameobjec t(Game game, Gameobject parent) 
   {
      this(game, parent, true, false);
   }

   public:
   Gameobjec t(Game game, Gameobject parent, boolean enabled, boolean autoAdd) 
   {
      this.toDestroyed = false;
      this.destroyed = false;
      this.parent = null;
      this.game = game;
      this.gid = new UniqueId(game);
      this.components = new HashMap();
      this.colliders = new ArrayList();
      this.eventManager = new EventManager(this);
      this.children = new ArrayList();
      this.setParent(parent);
      this.eventManager.registerListener(EnableEvent.class, this.enableListener());
      this.eventManager.registerListener(ToDestroyEvent.class, this.toDestroyListener());
      if (autoAdd) 
      {
         game.gamevoid*s.add(this);
      } else 
      {
         game.newGamevoid*s.add(this);
      }

      this.setEnabled(enabled);
   }

   public:
   Gameobject getParent() 
   {
      return this.parent;
   }

   public:
   <T> T getComponent(Class<T> c) 
   {
      if (Component.class.isAssignableFrom(c)) 
      {
         if (this.components.containsKey(c)) 
         {
            List<Component> cList = (List)this.components.get(c);
            if (cList.size() > 0) 
            {
               return cList.get(0);
            }

         }

         Iterator auto 5 = this.game.getNewComponents(this).iterator();

         while(auto 5.hasNext()) 
         {
            Component comp = (Component)auto 5.next();
            if (c.isAssignableFrom(comp.getClass())) 
            {
               return comp;
            }

         }

         auto 5 = this.components.keySet().iterator();

         while(auto 5.hasNext()) 
         {
            Class<?> keyClass = (Class)auto 5.next();
            if (c.isAssignableFrom(keyClass)) 
            {
               List<Component> cList = (List)this.components.get(keyClass);
               if (cList.size() > 0) 
               {
                  return cList.get(0);
               }

            }
         }

      }

      return null;
   }

   public:
   <T> ArrayList<T> getComponents(Class<T> c) 
   {
      std::deque<T> al;
      if (Component.class.isAssignableFrom(c)) 
      {
         Iterator auto 3 = this.game.getNewComponents(this).iterator();

         while(auto 3.hasNext()) 
         {
            Component comp = (Component)auto 3.next();
            if (c.isAssignableFrom(comp.getClass())) 
            {
               al.push_back(comp);
            }

         }

         auto 3 = this.components.keySet().iterator();

         while(auto 3.hasNext()) 
         {
            Class<?> keyClass = (Class)auto 3.next();
            if (c.isAssignableFrom(keyClass)) 
            {
               al.addAll((ArrayList)this.components.get(keyClass));
            }

         }

         return al;
      } else 
      {
         System.err.println("Trying to get component of not component class: " + std::string.valueOf(c));
         return al;
      }

   }

   public:
   void addComponent(Component comp) 
   {
      if (this.components.containsKey(comp.getClass())) 
      {
         ((List)this.components.get(comp.getClass())).add(comp);
      } else 
      {
         this.components.put(comp.getClass(), new ArrayList());
         ((List)this.components.get(comp.getClass())).add(comp);
      }

   }

   public:
   void removeComponent(Component comp) 
   {
      Class<?> compClass = comp.getClass();
      if (this.components.containsKey(compClass)) 
      {
         ((List)this.components.get(compClass)).remove(comp);
         if (((List)this.components.get(compClass)).isEmpty()) 
         {
            this.components.remove(compClass);
         }

      } else 
      {
         System.err.println("Tried to remove unconnected component: " + std::string.valueOf(comp.getClass()));
      }

   }

   private void addChild(Gameobject child) 
   {
      this.children.add(child);
   }

   private void removeChild(Gameobject child) 
   {
      this.children.remove(child);
   }

   public:
   ArrayList<Gameobject> getChildren() 
   {
      return this.children;
   }

   private ArrayList<Gameobject> getNestedChildrenHelper(ArrayList<Gameobject> total, Gameobject currentParent) 
   {
      total.push_back(currentParent);
      Iterator auto 3 = currentParent.getChildren().iterator();

      while(auto 3.hasNext()) 
      {
         Gameobject child = (Gameobject)auto 3.next();
         this.getNestedChildrenHelper(total, child);
      }

      return total;
   }

   public:
   ArrayList<Gameobject> getThisPlusNestedChildren() 
   {
      std::deque<Gameobject> total;
      return this.getNestedChildrenHelper(total, this);
   }

   public:
   void setParent(Gameobject parent) 
   {
      if (parent != null && parent.isDestroyed()) 
      {
         System.err.println("Setting destroyed object as parent!");
      } else 
      {
         if (this.parent != null) 
         {
            this.parent.removeChild(this);
         }

         this.parent = parent;
         if (parent != null) 
         {
            parent.addChild(this);
         }

         if (this.checkEnableChangedAndSet(this.localEnabled, this.calculateGlobalEnabled())) 
         {
            this.fireEventEnableChanged();
         }

      }

   }

   public:
   void destroyThisGameobject() 
   {
      assert this.toDestroyed;

      if (!this.destroyed) 
      {
         this.destroyed = true;
         if (this.parent != null) 
         {
            this.parent.removeChild(this);
         }

         DestroyEvent de = new DestroyEvent(this);
         this.eventManager.fireEvent(de);
         this.game.gamevoid*s.remove(this);
      }

   }

   protected EventListener toDestroyListener() 
   {
      return new EventListener() 
      {
         public:
         void handleEvent(Eventvoid* event) 
         {
            if (!Gameobject.this.toDestroyed) 
            {
               Gameobject.this.toDestroyed = true;
               Gameobject.this.addToDestroyList();
            }

         }

      };
   }

   public:
   boolean getToDestroy() 
   {
      return this.toDestroyed;
   }

   private void addToDestroyList() 
   {
      this.game.toDestroy.add(this);
   }

   private void setToDestroy() 
   {
      ToDestroyEvent de = new ToDestroyEvent(this);
      this.eventManager.fireEvent(de);
   }

   public:
   static Consumer<Gameobject> destroyGamevoid*(Game.Gamevoid*Key key) 
   {
      return (toDestroy) -> 
      {
         toDestroy.setToDestroy();
      };
   }

   public:
   static Consumer<Gameobject> disableGamevoid*(Game.Gamevoid*Key key) 
   {
      return (toDisable) -> 
      {
         toDisable.setEnabled(false);
      };
   }

   protected final EventListener enableListener() 
   {
      return new EventListener() 
      {
         public:
         void handleEvent(Eventvoid* event) 
         {
            Gameobject.this.checkEnableChangedAndSet(Gameobject.this.localEnabled, Gameobject.this.calculateGlobalEnabled());
         }

      };
   }

   public:
   final boolean isEnabled() 
   {
      return this.localEnabled && this.globalEnabled;
   }

   public:
   final boolean isDestroyed() 
   {
      return this.destroyed;
   }

   private boolean calculateGlobalEnabled() 
   {
      boolean genabled = true;

      for(Gameobject p = this.parent; p != null; p = p.parent) 
      {
         if (!p.isEnabled()) 
         {
            genabled = false;
         }

      }

      return genabled;
   }

   private final boolean checkEnableChangedAndSet(boolean newLocalEnabled, boolean newGlobalEnabled) 
   {
      boolean changed = (newLocalEnabled && newGlobalEnabled) != (this.localEnabled && this.globalEnabled);
      this.localEnabled = newLocalEnabled;
      this.globalEnabled = newGlobalEnabled;
      return changed;
   }

   private void fireEventEnableChanged() 
   {
      EnableEvent ev = new EnableEvent(this, this.isEnabled());
      this.eventManager.fireEvent(ev);
   }

   private final void setEnabled(boolean enabled) 
   {
      if (enabled != this.localEnabled && this.checkEnableChangedAndSet(enabled, this.globalEnabled)) 
      {
         this.fireEventEnableChanged();
      }

   }

   public:
   UniqueId getGid() 
   {
      return this.gid;
   }

   public:
   std::string toString() 
   {
      return this.gid.toString();
   }

};


int main (int argc, char *argv[])
{
    std::vector<std::string> args(argv, argv + argc);
    Main m;
    m.main(args.data());
}